set(_elf_dir "${CMAKE_CURRENT_BINARY_DIR}/elf")
set(_elf_script "${PROJECT_SOURCE_DIR}/src/platform/dc/shenmue1.ld")
set(_elf_converter "${PROJECT_SOURCE_DIR}/tools/dc/sysrof_to_elf.py")
find_program(_elf_cpp NAMES clang clang-17 gcc REQUIRED)
foreach(_tool as ld ranlib objcopy)
  find_program(_elf_${_tool} NAMES sh4-elf-${_tool} HINTS "${SHENMUE_DC_TOOLCHAIN_ROOT}/bin" REQUIRED)
endforeach()

if(_shc_static_layout)
  configure_file("${_shc_config_dir}/layout.ld" "${_elf_dir}/layout.ld" COPYONLY)
  set(_layout_dep "${_elf_dir}/layout.ld")
else()
  string(APPEND _game_sections ". = ABSOLUTE(__s1_hlib);\ngame.*(P P8 P16)\n")
endif()
file(GENERATE OUTPUT "${_elf_dir}/game.ld" CONTENT "${_game_sections}")
file(GENERATE OUTPUT "${_elf_dir}/work.ld" CONTENT "${_work_sections}")
file(GENERATE OUTPUT "${_elf_dir}/tables.ld" CONTENT "${_tables}")
file(GENERATE OUTPUT "${_elf_dir}/sdk.ld" CONTENT "${_shc_pre_sections}")
file(GENERATE OUTPUT "${_elf_dir}/runtime.ld" CONTENT "${_shc_post_sections}")
foreach(_unit boot_monitor start)
  set(_asm "${PROJECT_SOURCE_DIR}/src/platform/dc/${_unit}.S")
  add_custom_command(OUTPUT "${_elf_dir}/${_unit}.o"
    COMMAND "${_elf_cpp}" -E -P -x assembler-with-cpp "-I${PROJECT_SOURCE_DIR}/src" "-D${_shc_definition}=1"
      "${_asm}" -o "${_unit}.s"
    COMMAND "${_elf_as}" -little -isa=sh4 -o "${_unit}.o" "${_unit}.s"
    DEPENDS "${_asm}" "${PROJECT_SOURCE_DIR}/src/shenmue.h"
    WORKING_DIRECTORY "${_elf_dir}"
    VERBATIM)
endforeach()

add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.elf" "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.map"
  COMMAND "${Python3_EXECUTABLE}" "${_elf_converter}" --resident --ranlib "${_elf_ranlib}"
    "${CMAKE_CURRENT_BINARY_DIR}/objects.txt" link.rsp ${_shc_library_options}
  COMMAND "${_elf_ld}" --no-demangle -EL -T "${_elf_script}" -Map ../shenmue1_dc.map -o ../shenmue1_dc.elf
    boot_monitor.o start.o @link.rsp
  DEPENDS ${_shc_inputs} ${_shc_libraries} "${_elf_converter}" "${_elf_script}" "${CMAKE_CURRENT_BINARY_DIR}/objects.txt"
    ${_layout_dep} "${_elf_dir}/game.ld" "${_elf_dir}/work.ld" "${_elf_dir}/tables.ld"
    "${_elf_dir}/sdk.ld" "${_elf_dir}/runtime.ld" "${_elf_dir}/boot_monitor.o" "${_elf_dir}/start.o"
  WORKING_DIRECTORY "${_elf_dir}"
  VERBATIM)
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
  COMMAND "${_elf_objcopy}" -O binary shenmue1_dc.elf 1ST_READ.BIN
  DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/shenmue1_dc.elf"
  VERBATIM)
