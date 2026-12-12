option(SHENMUE_GFX_OPENGL_HELPER "Run the Dreamcast OpenGL renderer in a separate host process" OFF)
set(_gl_source "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/dc/host/render/gl")

if(NOT SHENMUE_GFX_OPENGL_HELPER)
  find_package(OpenGL REQUIRED)
  function(shenmue_gl_target target)
    target_sources(${target} PRIVATE "${_gl_source}/renderer.cpp" src/platform/sdl_host.cpp)
    target_link_libraries(${target} PRIVATE SDL2::SDL2 OpenGL::GL)
  endfunction()
  return()
endif()

include(ExternalProject)
find_program(SHENMUE_OPENGL_HOST_CXX NAMES c++ g++ clang++ REQUIRED)
set(_gl_build "${CMAKE_CURRENT_BINARY_DIR}/opengl-renderer")
ExternalProject_Add(shenmue_gl_renderer
  SOURCE_DIR "${_gl_source}"
  BINARY_DIR "${_gl_build}"
  CONFIGURE_COMMAND "${CMAKE_COMMAND}" -E env --unset=PKG_CONFIG_LIBDIR --unset=PKG_CONFIG_PATH
    "${CMAKE_COMMAND}" -S <SOURCE_DIR> -B <BINARY_DIR> -G "${CMAKE_GENERATOR}"
    "-DCMAKE_CXX_COMPILER=${SHENMUE_OPENGL_HOST_CXX}" "-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}"
  BUILD_COMMAND "${CMAKE_COMMAND}" --build <BINARY_DIR> --parallel 2
  BUILD_ALWAYS TRUE
  BUILD_BYPRODUCTS "${_gl_build}/shenmue-gl"
  INSTALL_COMMAND "")
function(shenmue_gl_target target)
  target_sources(${target} PRIVATE "${_gl_source}/remote.cpp")
  add_custom_target(${target}_renderer
    COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:${target}>"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${_gl_build}/shenmue-gl" "$<TARGET_FILE_DIR:${target}>/shenmue-gl"
    DEPENDS shenmue_gl_renderer
    VERBATIM)
  add_dependencies(${target} ${target}_renderer)
  set_property(TARGET ${target} PROPERTY SHENMUE_RENDER_HELPER "${_gl_build}/shenmue-gl")
endfunction()
