find_program(SHENMUE_HOST_CLANG NAMES clang-17 clang REQUIRED)
get_filename_component(_host_llvm_directory "${SHENMUE_HOST_CLANG}" REALPATH)
get_filename_component(_host_llvm_directory "${_host_llvm_directory}" DIRECTORY)
find_program(SHENMUE_HOST_LLD NAMES ld.lld HINTS "${_host_llvm_directory}" REQUIRED)
find_program(SHENMUE_HOST_OBJCOPY NAMES llvm-objcopy HINTS "${_host_llvm_directory}" REQUIRED)
find_program(SHENMUE_HOST_NM NAMES llvm-nm HINTS "${_host_llvm_directory}" REQUIRED)
find_program(SHENMUE_HOST_CXXFILT NAMES llvm-cxxfilt HINTS "${_host_llvm_directory}" REQUIRED)
find_package(OpenSSL REQUIRED COMPONENTS Crypto)
foreach(_host_library shenmue_common shenmue_d3t shenmue_gfx_standalone)
  if(TARGET ${_host_library})
    target_compile_options(${_host_library} PRIVATE -msse2 -mfpmath=sse)
  endif()
endforeach()
set(SHENMUE_DC_SDK_INCLUDE "" CACHE PATH "External Katana SDK headers")
set(SHENMUE_DC_DEBUG_FONT_SOURCE "" CACHE FILEPATH "External Dreamcast debug font binary")
if(NOT EXISTS "${SHENMUE_DC_SDK_INCLUDE}/ninjastr.h")
  message(FATAL_ERROR "Set SHENMUE_DC_SDK_INCLUDE to the external Katana Include directory")
endif()
if(NOT EXISTS "${SHENMUE_DC_DEBUG_FONT_SOURCE}")
  message(FATAL_ERROR "Set SHENMUE_DC_DEBUG_FONT_SOURCE to the external Dreamcast debug font binary")
endif()

set(_host_tools "${CMAKE_CURRENT_SOURCE_DIR}/cmake/host")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${_host_tools}/prepare.py" "${_host_tools}/sources.json" "${SHENMUE_DC_HOST_EVENT_MANIFEST}")
set(_host_source "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/dc/host")
set(SHENMUE_DC_HOST_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/${_host_cache}" CACHE PATH "Native compilation cache")
set(SHENMUE_DC_HOST_EVENT_JOBS 4 CACHE STRING "Concurrent native event compilations")
set(_host_build "${SHENMUE_DC_HOST_BUILD_DIR}")
set(_host_sdk "${_host_build}/sdk")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/prepare.py"
  --sdk "${SHENMUE_DC_SDK_INCLUDE}" --font "${SHENMUE_DC_DEBUG_FONT_SOURCE}" --output "${_host_sdk}" --platform linux
  COMMAND_ERROR_IS_FATAL ANY)
set(_host_event_options --source-dir "${CMAKE_CURRENT_SOURCE_DIR}" --build-dir "${_host_build}" --clang "${SHENMUE_HOST_CLANG}"
  --manifest "${SHENMUE_DC_HOST_EVENT_MANIFEST}" --platform linux
  --linker "${SHENMUE_HOST_LLD}" --objcopy "${SHENMUE_HOST_OBJCOPY}")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/events.py" ${_host_event_options} --generate-only COMMAND_ERROR_IS_FATAL ANY)

if(NOT SHENMUE_GFX_OPENGL)
set(_host_present_header "${_host_build}/include/native_present.h")
add_custom_command(OUTPUT "${_host_present_header}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${_host_build}/include"
  COMMAND shenmue_shader_compiler "${_host_source}/render/present_ps.hlsl" "${_host_present_header}" native_present_ps ps_5_0 "${_host_source}/render"
  DEPENDS "${_host_source}/render/present_ps.hlsl" shenmue_shader_compiler VERBATIM)
add_custom_target(gamejam_native_shaders DEPENDS "${_host_present_header}")

endif()

set(_host_defines)
if(SHENMUE_GFX_OPENGL)
  list(APPEND _host_defines --define SHENMUE_GFX_OPENGL=1)
else()
  list(APPEND _host_defines --define SHENMUE_D3T_LINUX=1)
endif()
if(SHEN_AUTO_TEST_ENABLED)
  list(APPEND _host_defines --define SHEN_AUTO_TEST_ENABLED=1)
endif()
set(_host_platform_includes "${OPENSSL_INCLUDE_DIR}")
if(NOT SHENMUE_GFX_OPENGL)
  list(APPEND _host_platform_includes "${SHENMUE_DXVK_INCLUDE_DIR}" "${SHENMUE_VKD3D_SHADER_INCLUDE_DIR}")
endif()
foreach(_host_library SDL2::SDL2 FAudio::FAudio)
  get_target_property(_host_library_includes ${_host_library} INTERFACE_INCLUDE_DIRECTORIES)
  list(APPEND _host_platform_includes ${_host_library_includes})
endforeach()
set(_host_objects)
function(shenmue_host_object relative mode)
  string(MAKE_C_IDENTIFIER "${relative}" name)
  set(object "${_host_build}/objects/${name}.o")
  set(includes)
  foreach(directory IN LISTS ZLIB_INCLUDE_DIRS)
    list(APPEND includes --include "${directory}")
  endforeach()
  if(mode STREQUAL "windows")
    foreach(directory IN LISTS _host_platform_includes)
      list(APPEND includes --include "${directory}")
    endforeach()
  endif()
  set(build_info "")
  if(relative STREQUAL "src/platform/dc/host/system.cpp")
    list(APPEND includes --include "${CMAKE_CURRENT_BINARY_DIR}/generated")
    set(build_info "${CMAKE_CURRENT_BINARY_DIR}/generated/shenmue_internal.h")
  endif()
  add_custom_command(OUTPUT "${object}"
    COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/compile.py" --clang "${SHENMUE_HOST_CLANG}" --platform linux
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
shenmue_host_mods()

file(READ "${_host_tools}/sources.json" _host_sources)
string(JSON _host_source_count LENGTH "${_host_sources}")
math(EXPR _host_last_source "${_host_source_count} - 1")
foreach(index RANGE ${_host_last_source})
  string(JSON source GET "${_host_sources}" ${index})
  shenmue_host_object("${source}" resident)
endforeach()
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  shenmue_host_object(src/s2/hiki_model.cpp resident)
endif()
foreach(source IN ITEMS system.cpp tables.cpp math/am2_math.cpp math/math_sdk.cpp math/mt7_packets.cpp
    render/sdk.cpp audio/aica.cpp audio/aica_stream.cpp audio/native_audio.cpp)
  shenmue_host_object("src/platform/dc/host/${source}" resident)
endforeach()
set(_host_resident_objects ${_host_objects})
foreach(source IN ITEMS main.cpp linux.cpp door_header.c events/event_loader.cpp render/gpu.cpp render/pvr.cpp
    render/shadow.cpp render/bump.cpp audio/backend.cpp audio/adxt.cpp audio/ahx.cpp
    services/files.cpp services/backup.cpp services/dma.cpp)
  shenmue_host_object("src/platform/dc/host/${source}" windows)
endforeach()
if(SHENMUE_GFX_OPENGL)
  shenmue_host_object(src/platform/dc/host/render/gl/client.cpp windows)
else()
  shenmue_host_object(src/platform/dc/host/render/autosort.cpp windows)
endif()
shenmue_host_object(src/common/gdi_disc.cpp windows)
shenmue_host_object(src/s2/aica_middleware.cpp windows)
shenmue_host_object(src/api/audio_faudio.cpp windows)

string(JSON _host_module_count LENGTH "${_host_manifest}" modules)
math(EXPR _host_last_module "${_host_module_count} - 1")
set(_host_event_objects)
foreach(index RANGE ${_host_last_module})
  string(JSON _host_module_name GET "${_host_manifest}" modules ${index} name)
  list(APPEND _host_event_objects "${_host_build}/events/${_host_module_name}.o")
endforeach()
add_custom_target(gamejam_native_events
  COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/events.py" ${_host_event_options} --jobs "${SHENMUE_DC_HOST_EVENT_JOBS}"
  BYPRODUCTS ${_host_event_objects}
  VERBATIM)
set_source_files_properties(${_host_event_objects} PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)

set(_host_aliases "${_host_build}/aliases.ld")
add_custom_command(OUTPUT "${_host_aliases}"
  COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/linux_aliases.py" --nm "${SHENMUE_HOST_NM}" --cxxfilt "${SHENMUE_HOST_CXXFILT}"
    --output "${_host_aliases}" ${_host_resident_objects}
  DEPENDS ${_host_resident_objects} "${_host_tools}/linux_aliases.py"
  VERBATIM)
add_custom_target(gamejam_native_aliases DEPENDS "${_host_aliases}")

add_executable(${_host_name} ${_host_objects} ${_host_event_objects} "${_host_sdk}/font.cpp")
set_target_properties(${_host_name} PROPERTIES LINKER_LANGUAGE CXX POSITION_INDEPENDENT_CODE OFF)
target_link_libraries(${_host_name} PRIVATE shenmue_common shenmue_d3t ZLIB::ZLIB Threads::Threads FAudio::FAudio OpenSSL::Crypto)
if(SHENMUE_GFX_OPENGL)
  shenmue_gl_target(${_host_name})
else()
  target_link_libraries(${_host_name} PRIVATE shenmue_gfx_standalone shenmue_dxvk_native SDL2::SDL2 "${SHENMUE_VKD3D_SHADER_LIBRARY}")
  add_dependencies(${_host_name} gamejam_native_shaders)
endif()

target_link_options(${_host_name} PRIVATE -no-pie "${_host_aliases}")
set_property(TARGET ${_host_name} APPEND PROPERTY LINK_DEPENDS "${_host_aliases}")
add_dependencies(${_host_name} gamejam_native_events gamejam_native_aliases)
