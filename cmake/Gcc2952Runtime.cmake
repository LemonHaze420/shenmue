get_filename_component(_gcc2952_build "${SHENMUE_DC_GCC2952_DIR}" DIRECTORY)
get_filename_component(_gcc2952_prefix "${_gcc2952_build}" DIRECTORY)
set(_gcc2952_source "${_gcc2952_prefix}/shenmue_event_gcc/gcc")
if(NOT EXISTS "${_gcc2952_source}/libgcc2.c")
  message(FATAL_ERROR "Missing pinned GCC runtime source: ${_gcc2952_source}/libgcc2.c")
endif()

set(_gcc2952_runtime_dir "${CMAKE_CURRENT_BINARY_DIR}/gcc2952-runtime")
file(GENERATE OUTPUT "${_gcc2952_runtime_dir}/cstdint" CONTENT "#pragma once\n#include \"common/legacy_types.hpp\"\n")
if(NOT EXISTS "${_gcc2952_runtime_dir}/_G_config.h")
  file(MAKE_DIRECTORY "${_gcc2952_runtime_dir}")
  set(_gcc2952_config_flags "${_shenmue_gcc2952_prefix} -O1 -ml -m4-single-only -I${SHENMUE_DC_GCC2952_DIR}/include -I${SHENMUE_DC_NEWLIB_SOURCE}/include")
  execute_process(COMMAND "${CMAKE_COMMAND}" -E env "CC=${CMAKE_C_COMPILER} ${_gcc2952_config_flags}"
    "CXX=${CMAKE_CXX_COMPILER} ${_gcc2952_config_flags}" "CONFIG_NM=${SHENMUE_DC_TOOLCHAIN_ROOT}/bin/sh4-elf-nm"
    sh "${SHENMUE_DC_GXX2952_SOURCE}/libio/gen-params" LIB_VERSION=2.8.0
    WORKING_DIRECTORY "${_gcc2952_runtime_dir}" OUTPUT_FILE "${_gcc2952_runtime_dir}/_G_config.h.tmp"
    ERROR_VARIABLE _gcc2952_config_error RESULT_VARIABLE _gcc2952_config_result)
  if(NOT _gcc2952_config_result EQUAL 0)
    message(FATAL_ERROR "Cannot configure the pinned C++ library: ${_gcc2952_config_error}")
  endif()
  file(RENAME "${_gcc2952_runtime_dir}/_G_config.h.tmp" "${_gcc2952_runtime_dir}/_G_config.h")
endif()

set(_gcc2952_objects)
foreach(_member _muldi3 _divdi3 _moddi3 _udivdi3 _umoddi3 _negdi2 _lshrdi3 _ashldi3 _ashrdi3 _ffsdi2
    _udiv_w_sdiv _udivmoddi4 _cmpdi2 _ucmpdi2 _floatdidf _floatdisf _fixunsdfsi _fixunssfsi _fixunsdfdi _fixdfdi
    _fixunssfdi _fixsfdi _fixxfdi _fixunsxfdi _floatdixf _fixunsxfsi _fixtfdi _fixunstfdi _floatditf
    __gcc_bcmp _varargs __dummy _eprintf _bb _shtab _clear_cache _trampoline __main _exit _ctors _pure)
  set(_target "shenmue_dc_gcc2952${_member}")
  set(_source "${_gcc2952_runtime_dir}/${_member}.c")
  configure_file("${_gcc2952_source}/libgcc2.c" "${_source}" COPYONLY)
  add_library(${_target} OBJECT "${_source}")
  target_compile_definitions(${_target} PRIVATE IN_GCC IN_LIBGCC2 __GCC_FLOAT_NOT_NEEDED inhibit_libc "L${_member}")
  target_include_directories(${_target} PRIVATE "${SHENMUE_DC_GCC2952_DIR}" "${_gcc2952_source}"
    "${_gcc2952_source}/config" "${_gcc2952_source}/../include")
  target_compile_options(${_target} PRIVATE -O2)
  list(APPEND _gcc2952_objects "$<TARGET_OBJECTS:${_target}>")
endforeach()

foreach(_precision sf df)
  set(_target "shenmue_dc_gcc2952_${_precision}")
  set(_source "${_gcc2952_runtime_dir}/fp-bit-${_precision}.c")
  configure_file("${_gcc2952_source}/config/fp-bit.c" "${_source}" COPYONLY)
  add_library(${_target} OBJECT "${_source}")
  target_compile_definitions(${_target} PRIVATE FLOAT_BIT_ORDER_MISMATCH)
  if(_precision STREQUAL "sf")
    target_compile_definitions(${_target} PRIVATE FLOAT)
  endif()
  target_compile_options(${_target} PRIVATE -O2)
  list(APPEND _gcc2952_objects "$<TARGET_OBJECTS:${_target}>")
endforeach()

foreach(_member _ashiftrt _ashiftrt_n _ashiftlt _lshiftrt _movstr _movstr_i4 _mulsi3 _sdivsi3 _udivsi3 _set_fpscr)
  set(_target "shenmue_dc_gcc2952${_member}")
  set(_source "${CMAKE_CURRENT_BINARY_DIR}/gcc2952-runtime/${_member}.S")
  file(GENERATE OUTPUT "${_source}" CONTENT "#define L${_member}\n#include \"${_gcc2952_source}/config/sh/lib1funcs.asm\"\n")
  add_library(${_target} OBJECT "${_source}")
  target_compile_options(${_target} PRIVATE -O2)
  list(APPEND _gcc2952_objects "$<TARGET_OBJECTS:${_target}>")
endforeach()

target_compile_options(shenmue_dc_gcc2952_fixunssfsi PRIVATE -Wa,--no-pad-sections)
target_compile_options(shenmue_dc_gcc2952_movstr_i4 PRIVATE -Wa,--no-pad-sections)

foreach(_member sdivsi3_i4 udivsi3_i4)
  set(_target "shenmue_dc_gcc2952_${_member}")
  set(_source "${_gcc2952_runtime_dir}/_${_member}.S")
  configure_file("${PROJECT_SOURCE_DIR}/src/s2/events/runtime/division_fpu.S" "${_source}" COPYONLY)
  add_library(${_target} OBJECT "${_source}")
  target_compile_definitions(${_target} PRIVATE "L_${_member}")
  list(APPEND _gcc2952_objects "$<TARGET_OBJECTS:${_target}>")
endforeach()


add_library(shenmue_dc_newlib_support OBJECT
  "${SHENMUE_DC_NEWLIB_SOURCE}/ctype/ctype_.c"
  "${SHENMUE_DC_NEWLIB_SOURCE}/errno/errno.c"
  "${SHENMUE_DC_NEWLIB_SOURCE}/reent/impure.c"
  "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/sf_isnan.c"
  "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/sf_isinf.c")
foreach(_member s_lib_ver s_matherr ef_fmod sf_frexp sf_cos kf_cos kf_sin ef_rem_pio2 kf_rem_pio2 sf_scalbn sf_copysign)
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/${_member}.c")
endforeach()
foreach(_member printf vprintf fprintf vfprintf findfp stdio fflush fwalk fvwrite wsetup makebuf)
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/stdio/${_member}.c")
endforeach()
foreach(_member dtoa mprec mbtowc_r)
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/stdlib/${_member}.c")
endforeach()
foreach(_member readr writer lseekr closer fstatr)
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/reent/${_member}.c")
endforeach()
target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/locale/locale.c")
set(_newlib_strings strrchr strstr strtok strtok_r)
if(SHENMUE_DC_TARGET STREQUAL "S2_EU")
  set(SHENMUE_EVENT_RUNTIME_TOOLCHAIN_CACHE "${SHENMUE_EVENT_TOOLCHAIN_CACHE}" CACHE PATH "GCC 2.95.3 and newlib 1.9.0 build cache")
  set(_runtime_gcc "${SHENMUE_EVENT_RUNTIME_TOOLCHAIN_CACHE}/event-gcc-2.95.3/src/shenmue_event_runtime_gcc-build/gcc")
  set(_runtime_libc "${SHENMUE_EVENT_RUNTIME_TOOLCHAIN_CACHE}/event-newlib-1.9.0/src/shenmue_event_newlib_190/newlib/libc")
  if(NOT EXISTS "${_runtime_gcc}/cc1" OR NOT EXISTS "${_runtime_libc}/machine/sh/strcpy.S")
    message(FATAL_ERROR "S2_EU requires the shenmue_event_runtime_gcc and shenmue_event_newlib_190 targets")
  endif()
  set(_newlib_format "${PROJECT_SOURCE_DIR}/src/s2/events/runtime")
  set(_eu_runtime "${_runtime_libc}/stdlib/atoi.c"
    "${_newlib_format}/sprintf.c" "${_newlib_format}/vsprintf.c" "${_newlib_format}/vsprintf_190.c"
    "${_newlib_format}/strtol.c")
  foreach(_member memchr memcmp memmove strcat strchr strlen strncat strncmp strncpy)
    list(APPEND _eu_runtime "${_runtime_libc}/string/${_member}.c")
  endforeach()
  target_sources(shenmue_dc_newlib_support PRIVATE ${_eu_runtime}
    "${_runtime_libc}/machine/sh/strcmp.S" "${_runtime_libc}/machine/sh/strcpy.S")
  set_property(SOURCE "${_runtime_libc}/machine/sh/strcpy.S" APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
  foreach(_member sf_cos sf_floor kf_rem_pio2)
    set_property(SOURCE "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/${_member}.c" APPEND PROPERTY COMPILE_OPTIONS -B${_runtime_gcc}/)
  endforeach()
  set_property(SOURCE ${_eu_runtime} APPEND PROPERTY COMPILE_OPTIONS
    -B${_runtime_gcc}/ -I${_runtime_libc}/include -O1 -g -fno-delayed-branch -Wa,--no-pad-sections)
  set_property(SOURCE "${_newlib_format}/sprintf.c" "${_newlib_format}/vsprintf.c"
    APPEND PROPERTY COMPILE_DEFINITIONS SHENMUE_EVENT_BOUNDED_PRINTF=1)
  set_property(SOURCE "${_newlib_format}/vsprintf.c" APPEND PROPERTY COMPILE_OPTIONS -ffunction-sections)
  set(_newlib_machine memcpy)
  set(_fmod_source "${_runtime_libc}/../libm/math/wf_fmod.c")
  set_property(SOURCE "${_fmod_source}" APPEND PROPERTY COMPILE_OPTIONS
    -B${_runtime_gcc}/ -I${_runtime_libc}/include -I${_runtime_libc}/../libm/common)
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/sf_floor.c")
  set_property(SOURCE "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/sf_floor.c" "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/kf_rem_pio2.c"
    APPEND PROPERTY COMPILE_DEFINITIONS floorf=shenmue_newlib_floorf)
  set(_newlib_math sf_cos sf_frexp sf_isnan kf_cos kf_sin ef_rem_pio2 kf_rem_pio2 sf_floor sf_scalbn sf_copysign)
  set(_newlib_flags -O1 -fno-delayed-branch)
else()
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/stdlib/atoi.c")
  set_property(SOURCE "${SHENMUE_DC_NEWLIB_SOURCE}/stdlib/atoi.c" APPEND PROPERTY COMPILE_OPTIONS -O2 -Wa,--no-pad-sections)
  list(APPEND _newlib_strings memchr memcmp memcpy strcat strchr strcmp strcpy strlen strncat strncmp strncpy)
  set(_newlib_format "${PROJECT_SOURCE_DIR}/src/s2/events/runtime")
  set_property(SOURCE "${_newlib_format}/sprintf.c" "${_newlib_format}/vsprintf.c"
    APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
  target_sources(shenmue_dc_newlib_support PRIVATE "${_newlib_format}/sprintf.c" "${_newlib_format}/vsprintf.c"
    "${_newlib_format}/memmove.c" "${_newlib_format}/strtol.c")
  set_property(SOURCE "${_newlib_format}/memmove.c" "${_newlib_format}/strtol.c" APPEND PROPERTY COMPILE_OPTIONS -O2 -Wa,--no-pad-sections)
  set(_newlib_machine memset)
  target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/sf_floor.c")
  set_property(SOURCE "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/sf_floor.c" "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/kf_rem_pio2.c"
    APPEND PROPERTY COMPILE_DEFINITIONS floorf=shenmue_newlib_floorf)
  set(_fmod_source "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/wf_fmod.c")
  set(_newlib_math sf_cos sf_frexp sf_isnan kf_cos kf_sin ef_rem_pio2 kf_rem_pio2 sf_floor sf_scalbn sf_copysign)
  set(_newlib_flags -O2)
endif()
set_property(SOURCE src/s2/events/runtime/strtol.c APPEND PROPERTY COMPILE_OPTIONS -include "${PROJECT_SOURCE_DIR}/src/platform/dc/newlib_errno.h")
target_sources(shenmue_dc_newlib_support PRIVATE src/s2/events/runtime/ctype.c)
set_property(SOURCE src/s2/events/runtime/ctype.c APPEND PROPERTY COMPILE_OPTIONS
  ${_newlib_flags} -Wa,--no-pad-sections)
target_sources(shenmue_dc_newlib_support PRIVATE "${_fmod_source}")
set_property(SOURCE "${_fmod_source}" APPEND PROPERTY COMPILE_OPTIONS
  -include "${PROJECT_SOURCE_DIR}/src/platform/dc/newlib_errno.h" ${_newlib_flags} -Wa,--no-pad-sections)
list(APPEND _newlib_math ef_fmod s_matherr s_lib_ver)
foreach(_member IN LISTS _newlib_math)
  set(_source "${SHENMUE_DC_NEWLIB_SOURCE}/../libm/math/${_member}.c")
  set_property(SOURCE "${_source}" APPEND PROPERTY COMPILE_OPTIONS ${_newlib_flags} -Wa,--no-pad-sections)
endforeach()
foreach(_member IN LISTS _newlib_strings)
  set(_source "${SHENMUE_DC_NEWLIB_SOURCE}/string/${_member}.c")
  target_sources(shenmue_dc_newlib_support PRIVATE "${_source}")
  set_property(SOURCE "${_source}" APPEND PROPERTY COMPILE_OPTIONS ${_newlib_flags} -Wa,--no-pad-sections)
endforeach()
target_sources(shenmue_dc_newlib_support PRIVATE "${SHENMUE_DC_NEWLIB_SOURCE}/machine/sh/${_newlib_machine}.S")
target_compile_definitions(shenmue_dc_newlib_support PRIVATE _mult=shenmue_newlib_mult)
target_compile_options(shenmue_dc_newlib_support PRIVATE -O2)
list(APPEND _gcc2952_objects "$<TARGET_OBJECTS:shenmue_dc_newlib_support>")

add_library(shenmue_dc_gcc2952 STATIC ${_gcc2952_objects})
set_target_properties(shenmue_dc_gcc2952 PROPERTIES LINKER_LANGUAGE C)
