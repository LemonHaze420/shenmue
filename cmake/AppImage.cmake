set(SHENMUE_APPIMAGE_RUNTIME "" CACHE FILEPATH "AppImage type 2 runtime for the target Linux system")

function(shenmue_add_appimage game title)
  set(name "${game}")
  if(_shenmue_version)
    string(TOLOWER "${_shenmue_version}" name)
  elseif(game STREQUAL "shenmue1" AND SHENMUE_S1_GAME STREQUAL "WHATS")
    set(name ws_d3t)
  endif()
  add_custom_target(${game}_appimage
    COMMAND python3 "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/appimage/package.py"
      --runtime "${SHENMUE_APPIMAGE_RUNTIME}" --output "$<TARGET_FILE_DIR:${game}>/${name}.AppImage"
      --title "${title}" --helper "$<TARGET_PROPERTY:${game},SHENMUE_RENDER_HELPER>" "$<TARGET_FILE:${game}>"
    DEPENDS ${game}
    VERBATIM)
  add_dependencies(appimage ${game}_appimage)
endfunction()

add_custom_target(appimage)
if(SHENMUE_BUILD_DC_HOST)
  if(SHENMUE_DC_TARGET STREQUAL "WHATS")
    shenmue_add_appimage("${_host_name}" "What's Shenmue")
  else()
    shenmue_add_appimage("${_host_name}" "Shenmue (${SHENMUE_DC_TARGET})")
  endif()
else()
  if(NOT _shenmue_title OR _shenmue_title STREQUAL "1")
    if(SHENMUE_S1_GAME STREQUAL "WHATS")
      shenmue_add_appimage(shenmue1 "What's Shenmue")
    else()
      shenmue_add_appimage(shenmue1 "Shenmue")
    endif()
  endif()
  if(NOT _shenmue_title OR _shenmue_title STREQUAL "2")
    shenmue_add_appimage(shenmue2 "Shenmue II")
  endif()
endif()
