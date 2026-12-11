find_program(SHENMUE_HOST_CLANG NAMES clang-17 clang REQUIRED)
set(SHENMUE_DC_SDK_INCLUDE "" CACHE PATH "External Katana SDK headers")
set(SHENMUE_DC_DEBUG_FONT_SOURCE "" CACHE FILEPATH "External Dreamcast debug font binary")
if(NOT EXISTS "${SHENMUE_DC_SDK_INCLUDE}/ninjastr.h")
  message(FATAL_ERROR "Set SHENMUE_DC_SDK_INCLUDE to the external Katana Include directory")
endif()
if(NOT EXISTS "${SHENMUE_DC_DEBUG_FONT_SOURCE}")
  message(FATAL_ERROR "Set SHENMUE_DC_DEBUG_FONT_SOURCE to the external Dreamcast debug font binary")
endif()
set(SHENMUE_DC_SAVE_ICON_SOURCE "" CACHE FILEPATH "VMU icon C data extracted from the selected game's assets")
if(NOT EXISTS "${SHENMUE_DC_SAVE_ICON_SOURCE}")
  message(FATAL_ERROR "Set SHENMUE_DC_SAVE_ICON_SOURCE to the generated VMU palette and icon C source")
endif()

set(_host_tools "${CMAKE_CURRENT_SOURCE_DIR}/cmake/native_host")
set(_host_source "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/dc/host")
set(_host_list "${_host_config}/objects.txt")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${_host_tools}/prepare.py" "${_host_list}" "${_host_config}/config.yml")
string(TOLOWER "native-${SHENMUE_DC_TARGET}" _host_cache)
set(SHENMUE_DC_HOST_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/${_host_cache}" CACHE PATH "Native compilation cache")
set(_host_build "${SHENMUE_DC_HOST_BUILD_DIR}")
set(_host_sdk "${_host_build}/sdk")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/prepare.py"
  --sdk "${SHENMUE_DC_SDK_INCLUDE}" --font "${SHENMUE_DC_DEBUG_FONT_SOURCE}" --output "${_host_sdk}" --platform linux
  COMMAND_ERROR_IS_FATAL ANY)

set(_host_present_header "${_host_build}/include/native_present.h")
add_custom_command(OUTPUT "${_host_present_header}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${_host_build}/include"
  COMMAND shenmue_shader_compiler "${_host_source}/render/present_ps.hlsl" "${_host_present_header}" native_present_ps ps_5_0 "${_host_source}/render"
  DEPENDS "${_host_source}/render/present_ps.hlsl" shenmue_shader_compiler VERBATIM)
add_custom_target(${_host_name}_shaders DEPENDS "${_host_present_header}")

set(_host_defines)
if(SHEN_AUTO_TEST_ENABLED)
  set(_host_defines --define SHEN_AUTO_TEST_ENABLED=1)
endif()
set(_host_platform_includes "${SHENMUE_DXVK_INCLUDE_DIR}" "${SHENMUE_VKD3D_SHADER_INCLUDE_DIR}")
foreach(_host_library SDL2::SDL2 FAudio::FAudio)
  get_target_property(_host_library_includes ${_host_library} INTERFACE_INCLUDE_DIRECTORIES)
  list(APPEND _host_platform_includes ${_host_library_includes})
endforeach()
set(_host_objects)
function(shenmue_host_object source mode)
  if(IS_ABSOLUTE "${source}")
    set(path "${source}")
    file(RELATIVE_PATH relative "${CMAKE_CURRENT_SOURCE_DIR}" "${source}")
  else()
    set(path "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
    set(relative "${source}")
  endif()
  string(MAKE_C_IDENTIFIER "${relative}" name)
  set(object "${_host_build}/objects/${name}.o")
  set(includes --include "${_host_build}/include" --include "${CMAKE_CURRENT_BINARY_DIR}/generated")
  foreach(directory IN LISTS ZLIB_INCLUDE_DIRS)
    list(APPEND includes --include "${directory}")
  endforeach()
  if(mode STREQUAL "windows")
    foreach(directory IN LISTS _host_platform_includes)
      list(APPEND includes --include "${directory}")
    endforeach()
  endif()
  add_custom_command(OUTPUT "${object}"
    COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/compile.py" --clang "${SHENMUE_HOST_CLANG}" --platform linux --source "${path}" --output "${object}"
      --source-dir "${CMAKE_CURRENT_SOURCE_DIR}" --sdk-dir "${_host_sdk}" --sdk-source "${SHENMUE_DC_SDK_INCLUDE}"
      --mode "${mode}" --target "${SHENMUE_DC_TARGET}" --heap-begin "${_host_heap_begin}" ${includes} ${_host_defines}
    DEPENDS "${path}" "${_host_tools}/compile.py" "${_host_source}/prelude.hpp" "${_host_present_header}" shenmue_build_info
    DEPFILE "${_host_build}/objects/${name}.d"
    VERBATIM)
  set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
  set(_host_objects ${_host_objects} "${object}" PARENT_SCOPE)
endfunction()

file(STRINGS "${_host_list}" _host_game_sources REGEX "[.]c$")
foreach(source IN LISTS _host_game_sources)
  if(NOT source MATCHES "^src/platform/dc/(runtime_dc|shc_runtime_dc)[.]c$")
    shenmue_host_object("${source}" resident)
  endif()
endforeach()
foreach(source IN ITEMS s1_runtime.c s1_ninja.c s1_scenario_sh4.c)
  shenmue_host_object("src/platform/dc/host/${source}" resident)
endforeach()
shenmue_host_object("${SHENMUE_DC_SAVE_ICON_SOURCE}" resident)
foreach(source IN ITEMS system.cpp render/sdk.cpp)
  shenmue_host_object("src/platform/dc/host/${source}" resident)
endforeach()
foreach(source IN ITEMS main.cpp linux.cpp render/gpu.cpp render/pvr.cpp render/shadow.cpp render/autosort.cpp
    audio/adxt.cpp audio/ahx.cpp audio/aica_responder.cpp services/files.cpp services/backup.cpp services/dma.cpp)
  shenmue_host_object("src/platform/dc/host/${source}" windows)
endforeach()
shenmue_host_object(src/common/gdi_disc.cpp windows)
shenmue_host_object(src/api/audio_faudio.cpp windows)

find_program(SHENMUE_HOST_NM NAMES llvm-nm-17 llvm-nm REQUIRED)
set(_host_aliases "${_host_build}/aliases.ld")
add_custom_command(OUTPUT "${_host_aliases}"
  COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/linux_aliases.py" --nm "${SHENMUE_HOST_NM}" --output "${_host_aliases}" ${_host_objects}
  DEPENDS ${_host_objects} "${_host_tools}/linux_aliases.py"
  VERBATIM)
add_custom_target(${_host_name}_aliases DEPENDS "${_host_aliases}")

add_executable(${_host_name} ${_host_objects})
set_target_properties(${_host_name} PROPERTIES LINKER_LANGUAGE CXX POSITION_INDEPENDENT_CODE OFF)
target_link_libraries(${_host_name} PRIVATE shenmue_common shenmue_d3t ZLIB::ZLIB Threads::Threads shenmue_gfx_standalone
  shenmue_dxvk_native SDL2::SDL2 FAudio::FAudio "${SHENMUE_VKD3D_SHADER_LIBRARY}" ${CMAKE_DL_LIBS})
target_link_options(${_host_name} PRIVATE -no-pie "${_host_aliases}")
set_property(TARGET ${_host_name} APPEND PROPERTY LINK_DEPENDS "${_host_aliases}")
add_dependencies(${_host_name} ${_host_name}_shaders ${_host_name}_aliases)
foreach(_host_library shenmue_common shenmue_d3t)
  target_compile_options(${_host_library} PRIVATE "-Dstatic_assert(...)=" -D_ALLOW_KEYWORD_MACROS -Wno-keyword-macro -Wno-c++11-narrowing)
endforeach()
