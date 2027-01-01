shenmue_host_object(src/api/audio_faudio.cpp platform)

if(_host_s2)
  find_program(SHENMUE_HOST_NM NAMES llvm-nm HINTS "${_host_llvm_directory}" REQUIRED)
  find_program(SHENMUE_HOST_CXXFILT NAMES llvm-cxxfilt HINTS "${_host_llvm_directory}" REQUIRED)
  set(_host_alias_options --cxxfilt "${SHENMUE_HOST_CXXFILT}")
  set(_host_alias_target gamejam_native_aliases)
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
else()
  find_program(SHENMUE_HOST_NM NAMES llvm-nm-17 llvm-nm REQUIRED)
  set(_host_alias_target ${_host_name}_aliases)
  set(_host_resident_objects ${_host_objects})
endif()

set(_host_aliases "${_host_build}/aliases.ld")
add_custom_command(OUTPUT "${_host_aliases}"
  COMMAND "${Python3_EXECUTABLE}" "${_host_tools}/linux_aliases.py" --nm "${SHENMUE_HOST_NM}" ${_host_alias_options}
    --output "${_host_aliases}" ${_host_resident_objects}
  DEPENDS ${_host_resident_objects} "${_host_tools}/linux_aliases.py" "${_host_tools}/names.rsp"
  VERBATIM)
add_custom_target(${_host_alias_target} DEPENDS "${_host_aliases}")

add_executable(${_host_name} ${_host_objects} ${_host_event_objects})
set_target_properties(${_host_name} PROPERTIES LINKER_LANGUAGE CXX POSITION_INDEPENDENT_CODE OFF)
target_link_libraries(${_host_name} PRIVATE shenmue_common shenmue_d3t ZLIB::ZLIB Threads::Threads FAudio::FAudio)
if(_host_s2)
  if(NOT SHENMUE_DC_HOST_DISC_ASSETS)
    target_sources(${_host_name} PRIVATE "${_host_sdk}/font.cpp")
  endif()
  target_link_libraries(${_host_name} PRIVATE OpenSSL::Crypto)
  add_dependencies(${_host_name} gamejam_native_events)
else()
  target_link_libraries(${_host_name} PRIVATE ${CMAKE_DL_LIBS})
endif()
if(SHENMUE_GFX_OPENGL)
  shenmue_gl_target(${_host_name})
else()
  target_link_libraries(${_host_name} PRIVATE shenmue_gfx_standalone shenmue_dxvk_native SDL2::SDL2 "${SHENMUE_VKD3D_SHADER_LIBRARY}")
  add_dependencies(${_host_name} ${_host_shaders})
endif()

target_link_options(${_host_name} PRIVATE -no-pie "${_host_aliases}")
set_property(TARGET ${_host_name} APPEND PROPERTY LINK_DEPENDS "${_host_aliases}")
add_dependencies(${_host_name} ${_host_alias_target})
