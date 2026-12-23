if(NOT CMAKE_SYSTEM_NAME STREQUAL "Generic" OR NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "SH4")
  message(FATAL_ERROR "Select cmake/toolchains/DreamcastS2.cmake in a separate build directory")
endif()

set(SHENMUE_DC_TARGET "S2_JP_GAMEJAM" CACHE STRING "Dreamcast resident executable")
set_property(CACHE SHENMUE_DC_TARGET PROPERTY STRINGS S2_JP_GAMEJAM S2_JP_1001 S2_EU S2_US)
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set(_shenmue_dc_definition SHENMUE_TARGET_S2_DC_JP_GAMEJAM=1)
  set(_shenmue_dc_segment 0x0c000000)
elseif(SHENMUE_DC_TARGET STREQUAL "S2_JP_1001")
  set(_shenmue_dc_definition SHENMUE_TARGET_S2_DC_JP_1001=1)
  set(_shenmue_dc_segment 0x8c000000)
elseif(SHENMUE_DC_TARGET STREQUAL "S2_EU")
  set(_shenmue_dc_definition SHENMUE_TARGET_S2_DC_EU=1)
  set(_shenmue_dc_segment 0x8c000000)
elseif(SHENMUE_DC_TARGET STREQUAL "S2_US")
  set(_shenmue_dc_definition SHENMUE_TARGET_S2_DC_US=1)
  set(_shenmue_dc_segment 0x8c000000)
else()
  message(FATAL_ERROR "Unsupported Dreamcast resident target: ${SHENMUE_DC_TARGET}")
endif()
if(NOT SHENMUE_DC_GCC2952)
  message(FATAL_ERROR "${SHENMUE_DC_TARGET} requires cmake/toolchains/DreamcastS2.cmake")
endif()
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(_s2_config_dir "${PROJECT_SOURCE_DIR}/config/${SHENMUE_DC_TARGET}")

shenmue_enhancement(SHEN_AUTO_TEST_ENABLED "Capture a fixed Press Start presentation" OFF)
if(SHEN_AUTO_TEST_ENABLED)
  set_property(SOURCE src/s2/title_control_dc.cpp src/s2/title_sprite_dc.cpp src/platform/dc/sdk.cpp
    APPEND PROPERTY COMPILE_DEFINITIONS SHEN_AUTO_TEST_ENABLED=1)
endif()

find_package(Git QUIET)
set(SHENMUE_COMMIT_HASH "" CACHE STRING "Source commit for builds without Git metadata")
add_custom_target(shenmue_build_info
  COMMAND "${CMAKE_COMMAND}" "-DSHENMUE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
    "-DSHENMUE_GENERATED_DIR=${CMAKE_CURRENT_BINARY_DIR}/generated"
    "-DSHENMUE_COMMIT_HASH=${SHENMUE_COMMIT_HASH}" "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CommitHash.cmake"
  BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/generated/shenmue_internal.h"
  VERBATIM
)

set(_dc_zlib_dir "${PROJECT_SOURCE_DIR}/reference/snd/aosdk/zlib")
if(SHENMUE_DC_GCC2952)
  set(_dc_zlib_input "${_dc_zlib_dir}")
  set(_dc_zlib_dir "${CMAKE_CURRENT_BINARY_DIR}/zlib")
  file(GLOB _dc_zlib_files CONFIGURE_DEPENDS "${_dc_zlib_input}/*.c" "${_dc_zlib_input}/*.h")
  foreach(_dc_zlib_file IN LISTS _dc_zlib_files)
    get_filename_component(_dc_zlib_name "${_dc_zlib_file}" NAME)
    configure_file("${_dc_zlib_file}" "${_dc_zlib_dir}/${_dc_zlib_name}" @ONLY NEWLINE_STYLE UNIX)
  endforeach()
endif()
add_library(shenmue_dc_zlib STATIC
  "${_dc_zlib_dir}/adler32.c" "${_dc_zlib_dir}/crc32.c" "${_dc_zlib_dir}/inflate.c"
  "${_dc_zlib_dir}/inffast.c" "${_dc_zlib_dir}/inftrees.c" "${_dc_zlib_dir}/zutil.c")
target_include_directories(shenmue_dc_zlib PUBLIC "${_dc_zlib_dir}")

find_package(Python3 REQUIRED COMPONENTS Interpreter)
include("${CMAKE_CURRENT_LIST_DIR}/DreamcastS2.cmake")

shenmue_enhancement(SHENMUE_DC_BUILD_HASH "Draw the source commit with the Dreamcast debug font" OFF)
foreach(_dc_target ${_shenmue_dc_core} ${_shenmue_dc_executable})
  add_dependencies(${_dc_target} shenmue_build_info)
  target_include_directories(${_dc_target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
  target_compile_definitions(${_dc_target} PRIVATE SHENMUE_DC_BUILD_HASH=$<BOOL:${SHENMUE_DC_BUILD_HASH}>)
endforeach()

if(SHENMUE_DC_GCC2952)
  target_sources(${_shenmue_dc_core} PRIVATE src/platform/dc/stack_spline.S)
else()
  target_sources(${_shenmue_dc_core} PRIVATE src/platform/dc/stack_spline.cpp)
endif()
target_link_libraries(${_shenmue_dc_executable} PRIVATE shenmue_dc_zlib)

set(SHENMUE_DC_SDK_LIBRARY_DIR "" CACHE PATH "External Katana SDK GNU archive directory")
if(NOT SHENMUE_DC_SDK_LIBRARY_DIR)
  message(FATAL_ERROR "Set SHENMUE_DC_SDK_LIBRARY_DIR to the external Katana GNU archive directory")
endif()
include("${CMAKE_CURRENT_LIST_DIR}/Gcc2952Runtime.cmake")
set(_dc_runtime_libraries shenmue_dc_gcc2952 "${SHENMUE_DC_TOOLCHAIN_ROOT}/sh4-elf/lib/libnosys.a")
set(_sdk_archives)
set(_sdk_runtime_aliases)
foreach(_runtime_function printf fprintf sprintf snprintf vprintf vfprintf vsprintf vsnprintf scanf fscanf sscanf vscanf vfscanf vsscanf
    acos acosf asin asinf atan atanf atan2 atan2f ceil ceilf cos cosf cosh coshf exp expf fabs fabsf floor floorf fmod fmodf
    frexp frexpf ldexp ldexpf log logf log10 log10f modf modff pow powf sin sinf sinh sinhf sqrt sqrtf tan tanf tanh tanhf)
  if(NOT SHENMUE_DC_GCC2952 OR _runtime_function MATCHES "^(v?(f|s)?printf|snprintf|vsnprintf|v?(f|s)?scanf)$"
      OR (SHENMUE_DC_TARGET MATCHES "^S2_" AND _runtime_function MATCHES "^cosf?$"))
    list(APPEND _sdk_runtime_aliases --redefine-sym "_${_runtime_function}=_shenmue_sdk_${_runtime_function}")
  endif()
endforeach()
set(_sdk_runtime_dir "${CMAKE_CURRENT_BINARY_DIR}/sdk-runtime")
file(MAKE_DIRECTORY "${_sdk_runtime_dir}")
foreach(_sdk_library ninja shinobi cri_adxs cri_san cri_fsel sg_mw sg_sd sh4nlfzn)
  set(_sdk_archive "${SHENMUE_DC_SDK_LIBRARY_DIR}/lib${_sdk_library}.a")
  if(NOT EXISTS "${_sdk_archive}")
    message(FATAL_ERROR "Missing Katana GNU library: ${_sdk_archive}")
  endif()
  set(_sdk_runtime_archive "${_sdk_runtime_dir}/lib${_sdk_library}.a")
  add_custom_command(OUTPUT "${_sdk_runtime_archive}"
    COMMAND "${CMAKE_OBJCOPY}" ${_sdk_runtime_aliases} "${_sdk_archive}" "${_sdk_runtime_archive}"
    COMMAND "${CMAKE_RANLIB}" "${_sdk_runtime_archive}"
    DEPENDS "${_sdk_archive}"
    VERBATIM)
  list(APPEND _sdk_archives "${_sdk_runtime_archive}")
endforeach()
add_custom_target(shenmue_dc_sdk DEPENDS ${_sdk_archives})
add_dependencies(${_shenmue_dc_executable} shenmue_dc_sdk)
target_include_directories(${_shenmue_dc_core} PUBLIC "${SHENMUE_DC_SDK_LIBRARY_DIR}/../Include")
target_link_libraries(${_shenmue_dc_executable} PRIVATE "${SHENMUE_DC_SDK_LIBRARY_DIR}/syscalls.obj" -Wl,--start-group ${_sdk_archives} ${_dc_runtime_libraries} -Wl,--end-group)

function(shenmue_dc_link_members archive)
  if(TARGET "${archive}")
    set(name "${archive}")
    set(archive "$<TARGET_FILE:${archive}>")
  else()
    get_filename_component(name "${archive}" NAME_WE)
  endif()
  set(directory "${CMAKE_CURRENT_BINARY_DIR}/sdk-runtime/${name}")
  file(MAKE_DIRECTORY "${directory}")
  set(objects ${ARGN})
  list(TRANSFORM objects PREPEND "${directory}/")
  add_custom_command(OUTPUT ${objects}
    COMMAND "${CMAKE_AR}" x "${archive}" ${ARGN}
    WORKING_DIRECTORY "${directory}"
    DEPENDS "${archive}"
    VERBATIM)
  set_source_files_properties(${objects} PROPERTIES EXTERNAL_OBJECT TRUE)
  target_sources(shenmue2_dc PRIVATE ${objects})
endfunction()

shenmue_dc_link_members("${_sdk_runtime_dir}/sysrof_nlobj.a"
  nlobjcem.obj)
shenmue_dc_link_members("${_sdk_runtime_dir}/sysrof_cri_adxn593.a"
  adx_fini.obj gdci.obj lsc.obj lsc_crs.obj lsc_err.obj lsc_ini.obj lsc_svr.obj mw_rnaer.obj sg_cvfs.obj
  adx_dcd.obj adx_errs.obj)
shenmue_dc_link_members("${_sdk_runtime_dir}/libcri_adxs.a"
  adx_rnas.obj.elf adx_sjd.obj.elf adx_amp.obj.elf adx_bsc.obj.elf adx_bsps.obj.elf adx_bwav.obj.elf
  adx_crs.obj.elf adx_fcch.obj.elf adx_xpnd.obj.elf adx_baif.obj.elf adx_bau.obj.elf adx_dcd3.obj.elf
  adx_qtbl.obj.elf)
shenmue_dc_link_members("${_sdk_runtime_dir}/libsg_mw.a"
  mw_rnacs.obj.elf sj_mem.obj.elf sj_rbf.obj.elf sj_uni.obj.elf sj_utl.obj.elf)
shenmue_dc_link_members("${_sdk_runtime_dir}/sysrof_naomi.a"
  memcpy32.obj nlltcalc2.obj nlltchke.obj nlmsta.obj nlfont.obj)
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set(_s2_shinobi_members gdDec_.obj.elf fmcrc_.obj.elf)
else()
  set(_s2_shinobi_members gdDec_.obj.elf)
  set(_s2_ninja_members kmtex_kamui_lib_.obj.elf)
endif()
shenmue_dc_link_members("${_sdk_runtime_dir}/libshinobi.a"
  lcdasm_.obj.elf mpasm_.obj.elf vmsasm_.obj.elf mpgbl_.obj.elf syIntChkDump_.obj.elf syIntChkIsr_.obj.elf
  ${_s2_shinobi_members})
shenmue_dc_link_members("${_sdk_runtime_dir}/libninja.a"
  kmsurfac_kamui_lib_.obj.elf internal_kamui_lib_.obj.elf ${_s2_ninja_members})
set(_s2_runtime_members
  _fixunssfsi.c.obj _movstr_i4.S.obj _sdivsi3_i4.S.obj _udivsi3_i4.S.obj atoi.c.obj ctype.c.obj ctype_.c.obj
  ef_fmod.c.obj ef_rem_pio2.c.obj kf_cos.c.obj kf_sin.c.obj s_lib_ver.c.obj s_matherr.c.obj wf_fmod.c.obj
  sf_cos.c.obj sf_copysign.c.obj sf_frexp.c.obj sf_isnan.c.obj sf_scalbn.c.obj strrchr.c.obj strstr.c.obj
  strtok.c.obj strtok_r.c.obj)
if(SHENMUE_DC_TARGET STREQUAL "S2_EU")
  list(APPEND _s2_runtime_members memchr.c.obj memcmp.c.obj memcpy.S.obj sprintf.c.obj
    strcat.c.obj strchr.c.obj strcmp.S.obj strcpy.S.obj strlen.c.obj strncmp.c.obj strncpy.c.obj
    vsprintf.c.obj vsprintf_190.c.obj)
else()
  list(APPEND _s2_runtime_members
    kf_rem_pio2.c.obj memchr.c.obj memcmp.c.obj memcpy.c.obj memset.S.obj
    sf_floor.c.obj sprintf.c.obj strcat.c.obj strchr.c.obj strcmp.c.obj strcpy.c.obj
    strlen.c.obj strncat.c.obj strncmp.c.obj strncpy.c.obj vsprintf.c.obj)
endif()
shenmue_dc_link_members(shenmue_dc_gcc2952 ${_s2_runtime_members})
shenmue_dc_link_members("${_sdk_runtime_dir}/libsh4nlfzn.a"
  longjmp.obj.elf setjmp.obj.elf __divls.obj.elf __divlu.obj.elf __modls.obj.elf __modlu.obj.elf
  __q_fmvn.obj.elf _errno.obj.elf)

target_link_options(shenmue2_dc PRIVATE -Wl,-q)
add_custom_target(shenmue2_dc_link DEPENDS shenmue2_dc)

set(SHENMUE_DC_MATCH_REFERENCE "" CACHE FILEPATH "Unmodified GDI or 1ST_READ.BIN of SHENMUE_DC_TARGET for matching")
if(SHENMUE_DC_MATCH_REFERENCE)
  find_program(SHENMUE_DC_OBJDIFF objdiff-cli HINTS "${CMAKE_CURRENT_BINARY_DIR}/tools")
  if(SHENMUE_DC_OBJDIFF)
    set(_s2_objdiff_args --objdiff "${SHENMUE_DC_OBJDIFF}")
  else()
    set(_s2_objdiff_args --summary-only)
  endif()
  add_custom_target(shenmue2_dc_match
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/match_image.py"
      --config "${_s2_config_dir}/config.yml" --reference "${SHENMUE_DC_MATCH_REFERENCE}"
      --elf "$<TARGET_FILE:shenmue2_dc>" --candidate "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
      --output-dir "${CMAKE_CURRENT_BINARY_DIR}/matching" ${_s2_objdiff_args}
    DEPENDS shenmue2_dc
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/matching/objdiff.json"
      "${CMAKE_CURRENT_BINARY_DIR}/matching/report.json"
    VERBATIM)
  add_custom_target(shenmue2_dc_report
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/match_image.py"
      --config "${_s2_config_dir}/config.yml" --reference "${SHENMUE_DC_MATCH_REFERENCE}"
      --elf "$<TARGET_FILE:shenmue2_dc>" --candidate "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
      --output-dir "${CMAKE_CURRENT_BINARY_DIR}/matching" --report-only
    DEPENDS shenmue2_dc
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/matching/image.json"
    VERBATIM)
  add_custom_target(shenmue2_dc_placed DEPENDS shenmue2_dc_report)
endif()
