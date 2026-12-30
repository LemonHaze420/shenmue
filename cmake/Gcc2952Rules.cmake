foreach(_language C CXX ASM)
  set(CMAKE_DEPFILE_FLAGS_${_language} "")
  set(CMAKE_${_language}_DEPENDS_USE_COMPILER FALSE)
  set(CMAKE_${_language}_USE_RESPONSE_FILE_FOR_OBJECTS FALSE)
endforeach()

find_program(SHENMUE_DC_ICONV NAMES iconv REQUIRED)
set(_suffix_C i)
set(_suffix_CXX ii)
foreach(lang C CXX)
  set(input "<OBJECT>.${_suffix_${lang}}")
  if(CMAKE_GENERATOR MATCHES "Ninja")
    set(CMAKE_DEPFILE_FLAGS_${lang} "-Wp,-MD,<DEP_FILE>")
  endif()
  set(CMAKE_${lang}_COMPILE_OBJECT
    "<CMAKE_${lang}_COMPILER> <DEFINES> <INCLUDES> <FLAGS> -E <SOURCE> -o <OBJECT>.utf8"
    "\"${SHENMUE_DC_ICONV}\" -f UTF-8 -t EUC-JP <OBJECT>.utf8 > ${input}"
    "<CMAKE_${lang}_COMPILER> <FLAGS> -c ${input} -o <OBJECT>"
    "\"${CMAKE_COMMAND}\" -E rm -f <OBJECT>.utf8 ${input}")
endforeach()
