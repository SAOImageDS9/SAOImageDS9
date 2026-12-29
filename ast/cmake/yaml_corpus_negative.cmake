# Check that check_yaml_corpus fails an object row whose expected dump
# differs from the dump of the Object the library reads, so that the
# tolerance it compares with is known to reject a real difference and not
# only to accept the last-digit drift of libm.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_yaml_corpus executable>
#   -DSRC=<staged fixtures root, holding yaml/corpus.txt>
#   -DWORK=<scratch directory>
#   -DNAME=<name of an object row>
# The row's files and corpus.txt are copied into ${WORK}/yaml and
# ${NAME}.native is altered by removing one space of the indentation of its
# second line.  The checker must exit with status 1 and report that the
# text differs from the altered file.

foreach(_arg CHECKER SRC WORK NAME)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "yaml_corpus_negative: -D${_arg} is required")
    endif()
endforeach()

file(REMOVE_RECURSE "${WORK}/yaml")
file(MAKE_DIRECTORY "${WORK}/yaml")
file(COPY "${SRC}/yaml/corpus.txt" DESTINATION "${WORK}/yaml")
file(GLOB _files "${SRC}/yaml/${NAME}.*")
file(COPY ${_files} DESTINATION "${WORK}/yaml")

set(_file "${NAME}.native")
file(READ "${WORK}/yaml/${_file}" _text)
string(REGEX REPLACE "^([^\n]*\n) " "\\1" _altered "${_text}")
if(_altered STREQUAL _text)
    message(FATAL_ERROR
            "yaml_corpus_negative: ${_file} has no indented second line")
endif()
file(WRITE "${WORK}/yaml/${_file}" "${_altered}")

execute_process(COMMAND "${CHECKER}" "${WORK}" "${NAME}"
                RESULT_VARIABLE _result
                OUTPUT_VARIABLE _output
                ERROR_VARIABLE _output)

if(NOT _result EQUAL 1)
    message(FATAL_ERROR
            "yaml_corpus_negative: expected exit status 1 for ${_file} "
            "without one space of indentation, got ${_result}\n${_output}")
endif()
if(NOT _output MATCHES "the text differs from ${_file}")
    message(FATAL_ERROR
            "yaml_corpus_negative: the checker did not report that the text "
            "differs from ${_file}\n${_output}")
endif()
message(STATUS
        "yaml_corpus_negative: ${_file} without one space of indentation is rejected")
