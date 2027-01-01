find_package(Python3 3.9 REQUIRED COMPONENTS Interpreter)

option(SHENMUE_DC_HOST_SH4_MATH "Use SH-4 vector and approximation instructions on the native host" OFF)

find_program(SHENMUE_DC_ICONV NAMES iconv HINTS "$ENV{ProgramFiles}/Git/usr/bin" REQUIRED)

macro(shenmue_host_options)
  list(APPEND _host_defines --iconv "${SHENMUE_DC_ICONV}")
  if(SHENMUE_DC_HOST_SH4_MATH)
    list(APPEND _host_defines --define SHENMUE_DC_HOST_SH4_MATH=1)
  endif()
  if(SHENMUE_DC_MODS AND NOT SHENMUE_DC_TARGET STREQUAL "WHATS")
    list(APPEND _host_defines --define SHENMUE_DC_MODS=1)
    shenmue_host_object(src/enhancements/mods_menu_dc.c resident)
    if(SHENMUE_DC_TARGET MATCHES "^S2_")
      shenmue_host_object(src/s2/mods_menu_dc.cpp resident)
    else()
      shenmue_host_object(src/s1/mods_menu_dc.c resident)
    endif()
  endif()
  if(SHENMUE_DC_TARGET STREQUAL "WHATS")
  find_program(SHENMUE_DC_ASMSH NAMES asmsh.exe HINTS "${SHENMUE_DC_SHC_ROOT}" PATH_SUFFIXES bin pc REQUIRED)
  file(STRINGS "${_host_list}" _host_assembly REGEX "(cycle_man_.*_code|vf_collision_.*_code|vf_vm|wave_kernel_code)_dc[.]src$")
  list(TRANSFORM _host_assembly PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
    if(WIN32)
      set(_host_triple i686-pc-windows-msvc)
    else()
      set(_host_triple i686-pc-linux-gnu)
    endif()
    set(_host_demo "${_host_build}/include/whats.inc")
    add_custom_command(OUTPUT "${_host_demo}"
      COMMAND "${Python3_EXECUTABLE}" -B "${_host_tools}/whats.py" "${SHENMUE_DC_ASMSH}" "${_host_demo}" ${_host_assembly}
        -- "${SHENMUE_HOST_CLANG}" -target ${_host_triple} -std=gnu11 -fms-extensions -fpack-struct=4 -w
        -DSHENMUE_TARGET_WHATS_DC=1 -DSHENMUE_DC_HOST=1 -DSHENMUE_DC_HOST_S1=1 -DSHENMUE_DC_HOST_WHATS=1 -DMATCHING=0
        -D_STRICT_UNION_ -include "${_host_source}/shc/dc_host_c.h" "-I${_host_source}/shc"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${_host_source}" "-I${_host_sdk}" "-I${SHENMUE_DC_SDK_INCLUDE}"
        "-I${CMAKE_CURRENT_BINARY_DIR}/generated" -x c "${_host_source}/whats.h"
      DEPENDS ${_host_assembly} "${SHENMUE_DC_ASMSH}" "${_host_source}/whats.h" shenmue_build_info
        "${_host_tools}/whats.py" "${CMAKE_CURRENT_SOURCE_DIR}/tools/dc/sysrof_to_elf.py"
      DEPFILE "${_host_demo}.d"
      VERBATIM)
  endif()
endmacro()

option(SHENMUE_DC_HOST_DISC_ASSETS "Read the VMU icon, debug font and sound data from disc at startup" OFF)
set(SHENMUE_DC_SDK_INCLUDE "" CACHE PATH "External Katana SDK headers")
if(NOT EXISTS "${SHENMUE_DC_SDK_INCLUDE}/ninjastr.h")
  message(FATAL_ERROR "Set SHENMUE_DC_SDK_INCLUDE to the external Katana Include directory")
endif()
set(_host_asset_defines)
set(_host_font_args)
if(SHENMUE_DC_TARGET STREQUAL "WHATS")
  set(_host_asset_defines --define SHENMUE_DC_HOST_WHATS=1)
  if(SHENMUE_DC_HOST_DISC_ASSETS)
    list(APPEND _host_asset_defines --define SHENMUE_DC_HOST_ASSET_OFFSET=0x8144)
  endif()
elseif(SHENMUE_DC_HOST_DISC_ASSETS)
  if(SHENMUE_DC_TARGET MATCHES "^S2_")
    file(STRINGS "config/${SHENMUE_DC_TARGET}/config.yml" font REGEX "^  debug_font:")
    if(NOT font MATCHES "address: (0x[0-9a-f]+)")
      message(FATAL_ERROR "Missing debug font address for ${SHENMUE_DC_TARGET}")
    endif()
    math(EXPR offset "(${CMAKE_MATCH_1} & 0xffffff) - 0x10000" OUTPUT_FORMAT HEXADECIMAL)
  elseif(SHENMUE_DC_TARGET STREQUAL "S1_US_SHENMUE")
    set(offset 0x25a1c0)
  elseif(SHENMUE_DC_TARGET STREQUAL "S1_US")
    set(offset 0x25a080)
  else()
    message(FATAL_ERROR "Missing disc asset offset for ${SHENMUE_DC_TARGET}")
  endif()
  set(_host_asset_defines --define SHENMUE_DC_HOST_ASSET_OFFSET=${offset})
else()
  set(SHENMUE_DC_DEBUG_FONT_SOURCE "" CACHE FILEPATH "External Dreamcast debug font binary")
  if(NOT EXISTS "${SHENMUE_DC_DEBUG_FONT_SOURCE}")
    message(FATAL_ERROR "Set SHENMUE_DC_DEBUG_FONT_SOURCE to the external Dreamcast debug font binary")
  endif()
  set(_host_font_args --font "${SHENMUE_DC_DEBUG_FONT_SOURCE}")
endif()

if(NOT SHENMUE_DC_TARGET MATCHES "^S2_")
  include(cmake/DreamcastHostS1.cmake)
  return()
endif()
set(SHENMUE_DC_TARGET "S2_JP_GAMEJAM" CACHE STRING "Dreamcast resident executable")
set_property(CACHE SHENMUE_DC_TARGET PROPERTY STRINGS S2_JP_GAMEJAM S2_JP_1001 S2_EU S2_US)
if(NOT SHENMUE_DC_TARGET MATCHES "^S2_(JP_GAMEJAM|JP_1001|EU|US)$")
  message(FATAL_ERROR "Unsupported native Dreamcast target: ${SHENMUE_DC_TARGET}")
endif()
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set(_host_name gamejam-native)
  set(_host_cache native-gamejam)
  set(_host_manifest_default "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/dc/host/events/modules.json")
else()
  string(TOLOWER "${SHENMUE_DC_TARGET}" _host_version)
  set(_host_name "${_host_version}-native")
  set(_host_cache "native-${_host_version}")
  set(_host_manifest_default "")
endif()
set(SHENMUE_DC_HOST_EVENT_MANIFEST "${_host_manifest_default}" CACHE FILEPATH "Verified native event module manifest for the selected build")
if(NOT EXISTS "${SHENMUE_DC_HOST_EVENT_MANIFEST}")
  message(FATAL_ERROR "Set SHENMUE_DC_HOST_EVENT_MANIFEST to the selected build's verified event metadata")
endif()
file(READ "${SHENMUE_DC_HOST_EVENT_MANIFEST}" _host_manifest)
string(JSON _host_event_target GET "${_host_manifest}" target)
string(REPLACE "S2_" "S2_DC_" _host_expected_event_target "${SHENMUE_DC_TARGET}")
if(NOT _host_event_target STREQUAL _host_expected_event_target)
  message(FATAL_ERROR "The native event manifest is for ${_host_event_target}, not ${_host_expected_event_target}")
endif()
target_compile_definitions(shenmue_d3t PRIVATE SHENMUE_DC_HOST_RENDERER=1)
foreach(_host_library shenmue_common shenmue_d3t)
  target_compile_options(${_host_library} PRIVATE "-Dstatic_assert(...)=" -D_ALLOW_KEYWORD_MACROS -Wno-keyword-macro -Wno-c++11-narrowing)
endforeach()
macro(shenmue_s2_resident_objects)
  file(READ "${_host_tools}/sources.json" _host_sources)
  string(JSON _host_source_count LENGTH "${_host_sources}")
  math(EXPR _host_last_source "${_host_source_count} - 1")
  foreach(index RANGE ${_host_last_source})
    string(JSON source GET "${_host_sources}" ${index})
    shenmue_host_object("${source}" resident)
  endforeach()
  if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
    shenmue_host_object(src/s2/hiki_model.cpp resident)
    shenmue_host_object(src/s2/title_save_sprite_dc.c resident)
    if(SHENMUE_DC_TARGET STREQUAL "S2_EU")
      shenmue_host_object(src/s2/pal_display_dc.cpp resident)
    endif()
  endif()
  foreach(source IN ITEMS system.cpp tables.cpp math/am2_math.cpp math/math_sdk.cpp math/mt7_packets.cpp math/runtime.cpp
      render/sdk.cpp audio/aica.cpp audio/aica_stream.cpp audio/native_audio.cpp)
    shenmue_host_object("src/platform/dc/host/${source}" resident)
  endforeach()
endmacro()

if(NOT WIN32)
  include(cmake/DreamcastHostLinux.cmake)
  return()
endif()
find_program(SHENMUE_HOST_CLANG NAMES clang REQUIRED)
get_filename_component(_host_llvm_directory "${SHENMUE_HOST_CLANG}" DIRECTORY)
find_program(SHENMUE_HOST_DLLTOOL NAMES llvm-dlltool HINTS "${_host_llvm_directory}" REQUIRED)
set(_host_tools "${CMAKE_CURRENT_SOURCE_DIR}/cmake/host")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${_host_tools}/prepare.py" "${_host_tools}/sources.json" "${SHENMUE_DC_HOST_EVENT_MANIFEST}")
set(_host_source "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/dc/host")
set(SHENMUE_DC_HOST_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/${_host_cache}" CACHE PATH "Native compilation cache")
set(SHENMUE_DC_HOST_EVENT_JOBS 1 CACHE STRING "Concurrent native event compilations")
set(_host_build "${SHENMUE_DC_HOST_BUILD_DIR}")
set(_host_sdk "${_host_build}/sdk")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/prepare.py"
  --sdk "${SHENMUE_DC_SDK_INCLUDE}" ${_host_font_args} --output "${_host_sdk}"
  COMMAND_ERROR_IS_FATAL ANY)

execute_process(COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/events.py"
  --source-dir "${CMAKE_CURRENT_SOURCE_DIR}" --build-dir "${_host_build}" --clang "${SHENMUE_HOST_CLANG}"
  --iconv "${SHENMUE_DC_ICONV}" --dlltool "${SHENMUE_HOST_DLLTOOL}" --resident-name "${_host_name}.exe" --manifest "${SHENMUE_DC_HOST_EVENT_MANIFEST}" --generate-only
  COMMAND_ERROR_IS_FATAL ANY)

set(_host_present_header "${_host_build}/include/native_present.h")
file(TO_NATIVE_PATH "${_host_source}/render/present_ps.hlsl" _host_present_source)
file(TO_NATIVE_PATH "${_host_present_header}" _host_present_output)
add_custom_command(OUTPUT "${_host_present_header}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${_host_build}/include"
  COMMAND "${SHENMUE_FXC}" /nologo /T ps_5_0 /E main /O3 /Gis /Vn native_present_ps /Fh "${_host_present_output}"
    "${_host_present_source}"
  DEPENDS "${_host_source}/render/present_ps.hlsl" VERBATIM)
add_custom_target(gamejam_native_shaders DEPENDS "${_host_present_header}")

set(_host_defines ${_host_asset_defines})
if(SHEN_AUTO_TEST_ENABLED)
  list(APPEND _host_defines --define SHEN_AUTO_TEST_ENABLED=1)
endif()
set(_host_objects)
function(shenmue_host_object relative mode)
  string(MAKE_C_IDENTIFIER "${relative}" name)
  set(object "${_host_build}/objects/${name}.obj")
  set(includes)
  foreach(directory IN LISTS ZLIB_INCLUDE_DIRS)
    list(APPEND includes --include "${directory}")
  endforeach()
  set(build_info "")
  if(relative STREQUAL "src/platform/dc/host/system.cpp")
    list(APPEND includes --include "${CMAKE_CURRENT_BINARY_DIR}/generated")
    set(build_info "${CMAKE_CURRENT_BINARY_DIR}/generated/shenmue_internal.h")
  endif()
  add_custom_command(OUTPUT "${object}"
    COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/compile.py" --clang "${SHENMUE_HOST_CLANG}"
      --source "${CMAKE_CURRENT_SOURCE_DIR}/${relative}" --output "${object}"
      --source-dir "${CMAKE_CURRENT_SOURCE_DIR}" --sdk-dir "${_host_sdk}" --sdk-source "${SHENMUE_DC_SDK_INCLUDE}"
      --mode "${mode}" --target "${SHENMUE_DC_TARGET}" --include "${_host_build}/include" ${includes} ${_host_defines}
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${relative}" "${_host_tools}/compile.py" "${_host_source}/prelude.hpp" "${_host_present_header}"
      "${_host_tools}/prepare.py" ${build_info}
    DEPFILE "${_host_build}/objects/${name}.d"
    VERBATIM)
  set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
  set(_host_objects ${_host_objects} "${object}" PARENT_SCOPE)
endfunction()
shenmue_host_options()

shenmue_s2_resident_objects()
foreach(source IN ITEMS main.cpp windows.cpp door_header.c events/event_loader.cpp render/gpu.cpp render/pvr.cpp
    render/shadow.cpp render/autosort.cpp render/bump.cpp audio/backend.cpp audio/adxt.cpp audio/ahx.cpp
    services/files.cpp services/backup.cpp services/dma.cpp)
  shenmue_host_object("src/platform/dc/host/${source}" windows)
endforeach()
shenmue_host_object(src/common/gdi_disc.cpp windows)
shenmue_host_object(src/s2/aica_middleware.cpp windows)

add_custom_target(gamejam_native_objects DEPENDS ${_host_objects})
set(CMAKE_CXX_LINK_EXECUTABLE
  "\"<CMAKE_LINKER>\" /nologo <CMAKE_CXX_LINK_FLAGS> <LINK_FLAGS> <OBJECTS> /out:<TARGET> /implib:<TARGET_IMPLIB> <LINK_LIBRARIES>")
add_executable(${_host_name} ${_host_objects})
if(NOT SHENMUE_DC_HOST_DISC_ASSETS)
  target_sources(${_host_name} PRIVATE "${_host_sdk}/font.cpp")
endif()
set_target_properties(${_host_name} PROPERTIES LINKER_LANGUAGE CXX MSVC_RUNTIME_LIBRARY MultiThreaded)
target_link_libraries(${_host_name} PRIVATE shenmue_common shenmue_d3t ZLIB::ZLIB Threads::Threads
  shenmue_gfx_standalone d3d11 dxgi d3dcompiler xinput9_1_0 user32 gdi32 shell32 advapi32 ole32 uuid)
target_link_options(${_host_name} PRIVATE "@${_host_tools}/names.rsp" /LARGEADDRESSAWARE /DYNAMICBASE:NO /OPT:REF /INCREMENTAL:NO /MANIFEST:EMBED
  /EXPORT:FTBL=shenmue_s2_event_function_table,DATA /EXPORT:g_frameCounter=?g_frameCounter@s2@shenmue@@3IA,DATA
  /EXPORT:g_actNumber=?g_actNumber@s2@shenmue@@3HA,DATA /EXPORT:g_currentMap=?g_currentMap@s2@shenmue@@3IA,DATA
  /EXPORT:g_entryPoint=?g_entryPoint@s2@shenmue@@3HA,DATA /EXPORT:g_storyStep=?g_storyStep@s2@shenmue@@3HA,DATA
  /EXPORT:g_eventTaskFlags1=?g_eventTaskFlags1@s2@shenmue@@3IA,DATA /EXPORT:g_eventTaskFlags2=?g_eventTaskFlags2@s2@shenmue@@3IA,DATA
  /EXPORT:g_eventTaskFlags3=?g_eventTaskFlags3@s2@shenmue@@3IA,DATA)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_link_options(${_host_name} PRIVATE "/EXPORT:g_hotLoadModule=?g_movieBootStatus@s2@shenmue@@3IA,DATA")
endif()
add_dependencies(${_host_name} gamejam_native_shaders)
get_target_property(_host_audio_type Microsoft::XAudio2Redist TYPE)
if(_host_audio_type STREQUAL "SHARED_LIBRARY")
  add_custom_command(TARGET ${_host_name} POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:Microsoft::XAudio2Redist>" "$<TARGET_FILE_DIR:${_host_name}>"
    VERBATIM)
endif()

add_custom_target(gamejam_native_events ALL
  COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/events.py" --source-dir "${CMAKE_CURRENT_SOURCE_DIR}"
    --build-dir "${_host_build}" --clang "${SHENMUE_HOST_CLANG}" --iconv "${SHENMUE_DC_ICONV}" --dlltool "${SHENMUE_HOST_DLLTOOL}"
    --resident-name "${_host_name}.exe" --manifest "${SHENMUE_DC_HOST_EVENT_MANIFEST}" --jobs "${SHENMUE_DC_HOST_EVENT_JOBS}"
  COMMAND "${CMAKE_COMMAND}" -E copy_directory "${_host_build}/events" "$<TARGET_FILE_DIR:${_host_name}>/events"
  VERBATIM)
add_dependencies(${_host_name} gamejam_native_events)
