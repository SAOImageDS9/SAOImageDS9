# Check that check_xml_corpus fails an object row whose expectation text
# differs from the text the library writes, so that the tolerance it
# compares with is known to reject a real difference and not only to accept
# the last-digit drift of libm.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_xml_corpus executable>
#   -DSRC=<staged fixtures root, holding xml/corpus.txt>
#   -DWORK=<scratch directory>
#   -DNAME=<name of an object row>
# The row's files and corpus.txt are copied into ${WORK}/xml and
# ${NAME}.indent.xml is altered by removing one space of the indentation of
# its second line.  The checker must exit with status 1 and report that the
# text differs from the altered file.

foreach(_arg CHECKER SRC WORK NAME)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "xml_corpus_negative: -D${_arg} is required")
    endif()
endforeach()

file(REMOVE_RECURSE "${WORK}/xml")
file(MAKE_DIRECTORY "${WORK}/xml")
file(COPY "${SRC}/xml/corpus.txt" DESTINATION "${WORK}/xml")
file(GLOB _files "${SRC}/xml/${NAME}.*")
file(COPY ${_files} DESTINATION "${WORK}/xml")

set(_file "${NAME}.indent.xml")
file(READ "${WORK}/xml/${_file}" _text)
string(REGEX REPLACE "^([^\n]*\n) " "\\1" _altered "${_text}")
if(_altered STREQUAL _text)
    message(FATAL_ERROR
            "xml_corpus_negative: ${_file} has no indented second line")
endif()
file(WRITE "${WORK}/xml/${_file}" "${_altered}")

execute_process(COMMAND "${CHECKER}" "${WORK}" "${NAME}"
                RESULT_VARIABLE _result
                OUTPUT_VARIABLE _output
                ERROR_VARIABLE _output)

if(NOT _result EQUAL 1)
    message(FATAL_ERROR
            "xml_corpus_negative: expected exit status 1 for ${_file} "
            "without one space of indentation, got ${_result}\n${_output}")
endif()
if(NOT _output MATCHES "the text differs from ${_file}")
    message(FATAL_ERROR
            "xml_corpus_negative: the checker did not report that the text "
            "differs from ${_file}\n${_output}")
endif()
message(STATUS
        "xml_corpus_negative: ${_file} without one space of indentation is rejected")
