find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(SHENMUE_DC_TARGET "S1_US_SHENMUE" CACHE STRING "S1 Dreamcast executable")
set_property(CACHE SHENMUE_DC_TARGET PROPERTY STRINGS S1_US_SHENMUE S1_JP S1_US S1_PASSPORT WHATS)
set(_shc_config_dir "${PROJECT_SOURCE_DIR}/config/${SHENMUE_DC_TARGET}")
if(NOT EXISTS "${_shc_config_dir}/config.yml")
  message(FATAL_ERROR "The SHC build supports S1_US_SHENMUE, S1_JP, S1_US, S1_PASSPORT and WHATS")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_shc_config_dir}/config.yml")
foreach(_key definition objects file_options)
  file(STRINGS "${_shc_config_dir}/config.yml" _shc_config_${_key} REGEX "^ *${_key}: [A-Za-z0-9_.]+$")
  string(REGEX REPLACE "^ *${_key}: " "" _shc_config_${_key} "${_shc_config_${_key}}")
  if(NOT _shc_config_${_key})
    message(FATAL_ERROR "config/${SHENMUE_DC_TARGET}/config.yml does not name its ${_key}")
  endif()
endforeach()
set(_shc_definition "${_shc_config_definition}")

set(SHENMUE_DC_SHC_ROOT "" CACHE PATH "Hitachi SHC 5.0 release 28 directory")
set(SHENMUE_DC_SDK_INCLUDE_DIR "" CACHE PATH "Katana SDK include directory")
set(SHENMUE_DC_SDK_LIBRARY_DIR "" CACHE PATH "Katana SDK library directory")
foreach(_tool shc asmsh lnk rof2bin)
  if(NOT EXISTS "${SHENMUE_DC_SHC_ROOT}/bin/${_tool}.exe")
    message(FATAL_ERROR "Set SHENMUE_DC_SHC_ROOT to an installed SHC toolchain; missing ${_tool}.exe")
  endif()
endforeach()
if(NOT IS_DIRECTORY "${SHENMUE_DC_SDK_INCLUDE_DIR}" OR NOT IS_DIRECTORY "${SHENMUE_DC_SDK_LIBRARY_DIR}")
  message(FATAL_ERROR "Set SHENMUE_DC_SDK_INCLUDE_DIR and SHENMUE_DC_SDK_LIBRARY_DIR to the external Katana SDK")
endif()

set(_shc_tool "${PROJECT_SOURCE_DIR}/tools/dc/shc.py")
set(_shc_headers "${CMAKE_CURRENT_BINARY_DIR}/include")
set(_shc_zlib "${PROJECT_SOURCE_DIR}/reference/snd/aosdk/zlib")
file(GLOB_RECURSE _shc_header_sources CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/src/*_dc.h"
  "${PROJECT_SOURCE_DIR}/src/*_dc.def" "${PROJECT_SOURCE_DIR}/src/*_dc.inc" "${PROJECT_SOURCE_DIR}/src/platform/dc/shc/include/*")
list(FILTER _shc_header_sources EXCLUDE REGEX "^s2/")
if(SHENMUE_DC_MODS AND NOT SHENMUE_DC_TARGET STREQUAL "WHATS")
  set(_shc_mods ON)
  list(APPEND _shc_header_sources enhancements/misc_mods.def enhancements/misc_mods_categories.def)
endif()
list(SORT _shc_header_sources)
string(REPLACE ";" "\n" _shc_header_text "${_shc_header_sources}")
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/headers.txt" CONTENT "${_shc_header_text}\n")
list(TRANSFORM _shc_header_sources PREPEND "${PROJECT_SOURCE_DIR}/src/")
add_custom_command(OUTPUT "${_shc_headers}/prepared.stamp"
  COMMAND "${Python3_EXECUTABLE}" "${_shc_tool}" prepare --source-root "${PROJECT_SOURCE_DIR}/src"
    --output "${_shc_headers}" --guard-prefix src --list "${CMAKE_CURRENT_BINARY_DIR}/headers.txt"
  COMMAND "${Python3_EXECUTABLE}" "${_shc_tool}" prepare --source-root "${PROJECT_SOURCE_DIR}/src/shenmue.h" --output "${_shc_headers}/shenmue.h"
  COMMAND "${Python3_EXECUTABLE}" "${_shc_tool}" prepare --source-root "${_shc_zlib}" --output "${CMAKE_CURRENT_BINARY_DIR}/zlib"
  COMMAND "${CMAKE_COMMAND}" -E touch "${_shc_headers}/prepared.stamp"
  DEPENDS ${_shc_header_sources} "${PROJECT_SOURCE_DIR}/src/shenmue.h" "${_shc_tool}" "${CMAKE_CURRENT_BINARY_DIR}/headers.txt"
  VERBATIM)
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/layout.stamp"
  COMMAND "${Python3_EXECUTABLE}" "${_shc_tool}" layout --compiler-root "${SHENMUE_DC_SHC_ROOT}"
    --include "${_shc_headers}" --include "${_shc_headers}/platform/dc/shc/include" --include "${SHENMUE_DC_SDK_INCLUDE_DIR}"
    --define "${_shc_definition}" --define SHENMUE_S1_SHC --define _STRICT_UNION_
    --output "${CMAKE_CURRENT_BINARY_DIR}/layout.obj"
  COMMAND "${CMAKE_COMMAND}" -E touch "${CMAKE_CURRENT_BINARY_DIR}/layout.stamp"
  DEPENDS "${_shc_headers}/prepared.stamp" "${_shc_tool}"
  VERBATIM)

set(_shc_objects)
set(_shc_source_text)
set(_shc_list "${_shc_config_dir}/${_shc_config_objects}")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_shc_list}")
file(STRINGS "${_shc_list}" _shc_sources)
if(_shc_mods)
  list(APPEND _shc_sources src/enhancements/mods_menu_dc.c src/s1/mods_menu_dc.c)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/enhancements/misc_mods.def")
  file(READ "${PROJECT_SOURCE_DIR}/src/enhancements/misc_mods.def" _mods_text)
  string(REGEX MATCHALL "SHENMUE_ENHANCEMENT_[A-Z0-9_]+" _mods_names "${_mods_text}")
  list(REMOVE_DUPLICATES _mods_names)
  set(_mods_defaults)
  foreach(_mods_name IN LISTS _mods_names)
    string(APPEND _mods_defaults "#ifndef ${_mods_name}\n#define ${_mods_name} 0\n#endif\n")
  endforeach()
  file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/mods/misc_mods_defaults.h" CONTENT "${_mods_defaults}" @ONLY NEWLINE_STYLE DOS)
endif()
foreach(_zlib_source adler32 crc32 inflate inffast inftrees zutil)
  list(APPEND _shc_sources "reference/snd/aosdk/zlib/${_zlib_source}.c")
endforeach()
set(SHENMUE_DC_MATCH_REFERENCE "" CACHE FILEPATH "Unmodified GDI or 1ST_READ.BIN of SHENMUE_DC_TARGET for matching")
set(SHENMUE_DC_SAVE_ICON_SOURCE "" CACHE FILEPATH "VMU icon C data extracted from the selected game's assets")
if(SHENMUE_DC_MATCH_REFERENCE AND NOT SHENMUE_DC_SAVE_ICON_SOURCE)
  execute_process(COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/match_image.py"
    --config "${_shc_config_dir}/config.yml" --reference "${SHENMUE_DC_MATCH_REFERENCE}"
    --output-dir "${CMAKE_CURRENT_BINARY_DIR}/resources" --prepare-reference
    COMMAND_ERROR_IS_FATAL ANY)
  set(SHENMUE_DC_SAVE_ICON_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/resources/save_icon_assets.c")
endif()
if(SHENMUE_DC_TARGET MATCHES "^S1_")
  if(NOT EXISTS "${SHENMUE_DC_SAVE_ICON_SOURCE}")
    message(FATAL_ERROR "Set SHENMUE_DC_SAVE_ICON_SOURCE to the generated VMU palette and icon C source")
  endif()
  list(APPEND _shc_sources "${SHENMUE_DC_SAVE_ICON_SOURCE}")
endif()
set(_shc_file_options "${_shc_config_dir}/${_shc_config_file_options}")
set(_shc_file_option_lines)
if(EXISTS "${_shc_file_options}")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_shc_file_options}")
  file(STRINGS "${_shc_file_options}" _shc_file_option_lines)
endif()
get_filename_component(_shc_compilers "${SHENMUE_DC_SHC_ROOT}" DIRECTORY)
set(SHENMUE_DC_SHC_S1_ROOT "" CACHE PATH "SHC directory for Shenmue I game code in place of release 28 (empty: SHENMUE_DC_SHC_ROOT)")
set(_shc_default_root "${SHENMUE_DC_SHC_ROOT}")
if(SHENMUE_DC_SHC_S1_ROOT AND NOT SHENMUE_DC_TARGET STREQUAL "WHATS")
  set(_shc_default_root "${SHENMUE_DC_SHC_S1_ROOT}")
endif()
foreach(_source IN LISTS _shc_sources)
  set(_shc_source_options)
  if(NOT SHENMUE_DC_MATCHING)
    list(APPEND _shc_source_options --define MATCHING=0)
  endif()
  if(_shc_mods)
    list(APPEND _shc_source_options --define SHENMUE_DC_MODS=1 --include "${CMAKE_CURRENT_BINARY_DIR}/mods")
  endif()
  set(_shc_source_root "${_shc_default_root}")
  if(_source MATCHES "^reference/snd/aosdk/zlib/")
    list(APPEND _shc_source_options --define _MSC_VER=0 --define __TURBOC__=0)
  endif()
  foreach(_line IN LISTS _shc_file_option_lines)
    string(REPLACE "\t" ";" _fields "${_line}")
    list(GET _fields 0 _option_source)
    if(_option_source STREQUAL _source)
      list(GET _fields 1 _option_compiler)
      if(_option_compiler STREQUAL "pcv5r28")
        set(_shc_source_root "${_shc_default_root}")
      else()
        set(_shc_source_root "${_shc_compilers}/${_option_compiler}")
      endif()
      list(LENGTH _fields _field_count)
      if(_field_count GREATER 2)
        list(GET _fields 2 _option_flags)
        separate_arguments(_option_flags UNIX_COMMAND "${_option_flags}")
        foreach(_flag IN LISTS _option_flags)
          list(APPEND _shc_source_options "--option=${_flag}")
        endforeach()
      endif()
    endif()
  endforeach()
  if(IS_ABSOLUTE "${_source}")
    set(_source_path "${_source}")
    get_filename_component(_relative "${_source}" NAME)
  else()
    set(_source_path "${PROJECT_SOURCE_DIR}/${_source}")
    string(REGEX REPLACE "^src/(s1/)?" "" _relative "${_source}")
  endif()
  string(REGEX REPLACE "[.](c|src)$" ".obj" _relative "${_relative}")
  set(_object "${CMAKE_CURRENT_BINARY_DIR}/objects/${_relative}")
  add_custom_command(OUTPUT "${_object}"
    COMMAND "${Python3_EXECUTABLE}" "${_shc_tool}" compile --compiler-root "${_shc_source_root}"
      --source "${_source_path}" --output "${_object}"
      --include "${_shc_headers}" --include "${_shc_headers}/platform/dc/shc/include" --include "${SHENMUE_DC_SDK_INCLUDE_DIR}"
      --include "${CMAKE_CURRENT_BINARY_DIR}/zlib"
      --define "${_shc_definition}" --define SHENMUE_S1_SHC --define _STRICT_UNION_ ${_shc_source_options}
    DEPENDS "${_source_path}" "${CMAKE_CURRENT_BINARY_DIR}/layout.stamp" "${_shc_tool}"
    VERBATIM)
  list(APPEND _shc_objects "${_object}")
  string(APPEND _shc_source_text "${_source}\t${_object}\n")
endforeach()
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sources.tsv" CONTENT "${_shc_source_text}")

set(_shc_inputs)
foreach(_startup strt1 strt2 systemid toc sg_sec sg_arejp sg_areus sg_areec sg_are00 sg_are01 sg_are02 sg_are03 sg_are04 sg_ini aip)
  if(NOT EXISTS "${SHENMUE_DC_SDK_LIBRARY_DIR}/${_startup}.obj")
    message(FATAL_ERROR "Missing Katana startup object: ${_startup}.obj")
  endif()
  list(APPEND _shc_inputs "${SHENMUE_DC_SDK_LIBRARY_DIR}/${_startup}.obj")
endforeach()
set(SHENMUE_DC_SDK_RELEASE_LIBRARY_DIRS "" CACHE STRING "Library directories of other Katana SDK releases as NAME=DIR, for config libraries rows")
file(STRINGS "${_shc_config_dir}/config.yml" _shc_config_libraries REGEX "^ *libraries: [A-Za-z0-9_.]+$")
string(REGEX REPLACE "^ *libraries: " "" _shc_config_libraries "${_shc_config_libraries}")
set(_shc_library_rows)
if(_shc_config_libraries)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_shc_config_dir}/${_shc_config_libraries}")
  file(STRINGS "${_shc_config_dir}/${_shc_config_libraries}" _shc_library_rows)
else()
  foreach(_library ninja kamui2 shinobi cri_adxs cri_san cri_fsel sg_mw sg_sd sh4nlfzn)
    list(APPEND _shc_library_rows "sdk\t${_library}.lib")
  endforeach()
endif()
set(_shc_libraries)
set(_shc_library_options)
function(_shc_library_path _library_root _library _output)
  set(_path)
  if(_library_root STREQUAL "sdk")
    set(_path "${SHENMUE_DC_SDK_LIBRARY_DIR}/${_library}")
  elseif(_library_root STREQUAL "compiler")
    set(_path "${SHENMUE_DC_SHC_ROOT}/lib/${_library}")
  elseif(NOT _shc_mods)
    foreach(_release IN LISTS SHENMUE_DC_SDK_RELEASE_LIBRARY_DIRS)
      if(_release MATCHES "^${_library_root}=(.+)$")
        set(_path "${CMAKE_MATCH_1}/${_library}")
      endif()
    endforeach()
  endif()
  if(_path AND NOT EXISTS "${_path}")
    message(FATAL_ERROR "Missing Katana library: ${_path}")
  endif()
  set(${_output} "${_path}" PARENT_SCOPE)
endfunction()
foreach(_row IN LISTS _shc_library_rows)
  string(REPLACE "\t" ";" _fields "${_row}")
  list(GET _fields 0 _library_root)
  list(GET _fields 1 _library)
  _shc_library_path("${_library_root}" "${_library}" _path)
  if(NOT _path)
    continue()
  endif()
  list(LENGTH _fields _field_count)
  if(_field_count GREATER 2)
    list(GET _fields 2 _module)
    string(REGEX REPLACE "[.]lib$" "" _stem "${_library}")
    set(_module_dir "${CMAKE_CURRENT_BINARY_DIR}/modules/${_library_root}_${_stem}_${_module}")
    file(MAKE_DIRECTORY "${_module_dir}")
    file(WRITE "${_module_dir}/extract.sub" "library in.lib\r\noutput ${_module}.lib\r\nextract ${_module}\r\nexit\r\n")
    add_custom_command(OUTPUT "${_module_dir}/${_module}.lib"
      COMMAND "${CMAKE_COMMAND}" -E copy "${_path}" "${_module_dir}/in.lib"
      COMMAND "${CMAKE_COMMAND}" -E rm -f "${_module_dir}/${_module}.lib"
      COMMAND "${Python3_EXECUTABLE}" -c
        "import sys; from pathlib import Path; sys.path.insert(0, sys.argv[1]); import shc; sys.exit(shc.run_tool(Path(sys.argv[2]), 'lbr', ['-SUB=extract.sub'], Path(sys.argv[3])))"
        "${PROJECT_SOURCE_DIR}/tools/dc" "${SHENMUE_DC_SHC_ROOT}" "${_module_dir}"
      COMMAND "${CMAKE_COMMAND}" -E rm -f "${_module_dir}/in.lib"
      DEPENDS "${_path}" "${_shc_tool}"
      VERBATIM)
    set(_path "${_module_dir}/${_module}.lib")
  endif()
  list(APPEND _shc_libraries "${_path}")
  list(APPEND _shc_library_options --library "${_path}")
endforeach()
set(_shc_sections "IP(8C008000),DSGLH,DSGLE,P,C,C32,D,D32,DSG_INIT_,DSG_END_,CSG_$VTBL,D_INIT_,D_END_,C_$VTBL,R,R32,PSG,CSG,CSG32,DSG,DSG32,RSG,RSG32,DALIGN32,DALIGN32V,$G0,$G1,B,B32,BSG,BSG32,BALIGN32END(8C010000)")
file(STRINGS "${_shc_config_dir}/config.yml" _shc_config_layout REGEX "^ *layout: [A-Za-z0-9_.]+$")
string(REGEX REPLACE "^ *layout: " "" _shc_config_layout "${_shc_config_layout}")
set(_shc_layout_pre)
set(_shc_layout_post)
set(_shc_layout_dynamic)
if(_shc_config_layout AND NOT _shc_mods)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_shc_config_dir}/${_shc_config_layout}")
  file(STRINGS "${_shc_config_dir}/${_shc_config_layout}" _shc_layout_rows)
  set(_shc_layout_tool "${CMAKE_CURRENT_LIST_DIR}/dc_layout.py")
  set(_shc_layout_dir "${CMAKE_CURRENT_BINARY_DIR}/layout")
  set(_index 0)
  foreach(_row IN LISTS _shc_layout_rows)
    string(REPLACE "\t" ";" _fields "${_row}")
    list(GET _fields 0 _kind)
    if(_kind STREQUAL "start")
      list(GET _fields 1 _shc_sections)
      continue()
    endif()
    list(GET _fields 1 _section)
    list(GET _fields 2 _library_root)
    list(GET _fields 3 _library)
    list(GET _fields 4 _module)
    list(GET _fields 5 _pad)
    set(_alignment 4)
    set(_realign)
    list(LENGTH _fields _count)
    if(_count GREATER 6)
      list(GET _fields 6 _option)
      if(_option MATCHES "^[0-9]+$")
        set(_alignment "${_option}")
        set(_realign --realign "${_section}")
      else()
        set(_realign --rename "${_option}=${_section}")
      endif()
    endif()
    _shc_library_path("${_library_root}" "${_library}" _path)
    if(NOT _path)
      continue()
    endif()
    math(EXPR _index "${_index} + 1")
    set(_objects)
    set(_target)
    if(_pad MATCHES "^@([0-9A-Fa-f]+)$")
      set(_target "${CMAKE_MATCH_1}")
    elseif(_pad GREATER 0)
      set(_object "${_shc_layout_dir}/pad${_index}.obj")
      add_custom_command(OUTPUT "${_object}"
        COMMAND "${Python3_EXECUTABLE}" "${_shc_layout_tool}" --tools "${PROJECT_SOURCE_DIR}/tools/dc" --compiler-root "${SHENMUE_DC_SHC_ROOT}"
          pad --section "${_section}" --size "${_pad}" --output "${_object}"
        DEPENDS "${_shc_layout_tool}" "${_shc_tool}"
        VERBATIM)
      list(APPEND _objects "${_object}")
    endif()
    set(_object "${_shc_layout_dir}/m${_index}/${_module}.obj")
    add_custom_command(OUTPUT "${_object}"
      COMMAND "${Python3_EXECUTABLE}" "${_shc_layout_tool}" --tools "${PROJECT_SOURCE_DIR}/tools/dc" --compiler-root "${SHENMUE_DC_SHC_ROOT}"
        module --library "${_path}" --module "${_module}" --output "${_object}" ${_realign}
      DEPENDS "${_path}" "${_shc_layout_tool}" "${_shc_tool}"
      VERBATIM)
    list(APPEND _objects "${_object}")
    if(_target)
      string(APPEND _shc_layout_dynamic "${_object}\t${_section}\t${_module}\t${_target}\t${_alignment}\n")
    endif()
    if(_kind STREQUAL "pre")
      list(APPEND _shc_layout_pre ${_objects})
    else()
      list(APPEND _shc_layout_post ${_objects})
    endif()
  endforeach()
endif()
set(_shc_inputs ${_shc_layout_pre} ${_shc_inputs} ${_shc_objects} ${_shc_layout_post})
string(REPLACE ";" "\n" _shc_input_text "${_shc_inputs}")
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/objects.txt" CONTENT "${_shc_input_text}\n")
set(_shc_link_command "${Python3_EXECUTABLE}" "${_shc_tool}" link --compiler-root "${SHENMUE_DC_SHC_ROOT}")
if(_shc_layout_dynamic)
  file(GENERATE OUTPUT "${_shc_layout_dir}/dynamic.txt" CONTENT "${_shc_layout_dynamic}")
  set(_shc_link_command "${Python3_EXECUTABLE}" "${_shc_layout_tool}" --tools "${PROJECT_SOURCE_DIR}/tools/dc"
    --compiler-root "${SHENMUE_DC_SHC_ROOT}" link --dynamic "${_shc_layout_dir}/dynamic.txt")
endif()
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.abs" "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.map"
  COMMAND ${_shc_link_command}
    --objects-file "${CMAKE_CURRENT_BINARY_DIR}/objects.txt" ${_shc_library_options}
    --entry SG_SEC --sections "${_shc_sections}" --output "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.abs"
  DEPENDS ${_shc_inputs} ${_shc_libraries} "${_shc_tool}" "${CMAKE_CURRENT_BINARY_DIR}/objects.txt" ${_shc_layout_tool}
  VERBATIM)
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
  COMMAND "${Python3_EXECUTABLE}" "${_shc_tool}" binary --compiler-root "${SHENMUE_DC_SHC_ROOT}"
    --input "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.abs" --base 0x8c010000 --output "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
  DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.abs" "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.map" "${_shc_tool}"
  VERBATIM)
add_custom_target(shenmue1_dc ALL DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN")

if(SHENMUE_DC_MATCH_REFERENCE)
  if(NOT EXISTS "${SHENMUE_DC_MATCH_REFERENCE}")
    message(FATAL_ERROR "Missing reference: ${SHENMUE_DC_MATCH_REFERENCE}")
  endif()
  set(_shc_match_args --config "${_shc_config_dir}/config.yml" --build-dir "${CMAKE_CURRENT_BINARY_DIR}" --reference "${SHENMUE_DC_MATCH_REFERENCE}")
  add_custom_target(shenmue1_dc_match
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/match_image.py" ${_shc_match_args}
      --output-dir "${CMAKE_CURRENT_BINARY_DIR}/matching"
    DEPENDS shenmue1_dc
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/matching/image.json" "${CMAKE_CURRENT_BINARY_DIR}/matching/functions.tsv"
    VERBATIM)
  add_custom_target(shenmue1_dc_placed
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/configure.py" ${_shc_match_args}
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/place_image.py" ${_shc_match_args}
    DEPENDS shenmue1_dc
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/placed/1ST_READ.BIN" "${CMAKE_CURRENT_BINARY_DIR}/placed/image.json"
      "${CMAKE_CURRENT_BINARY_DIR}/placed/functions.tsv" "${CMAKE_CURRENT_BINARY_DIR}/matching/units.json"
    VERBATIM)
endif()
