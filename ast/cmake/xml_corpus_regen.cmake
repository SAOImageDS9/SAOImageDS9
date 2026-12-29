# Recapture the expectation files of every row of the XML corpus from the
# library, with the --write option of check_xml_corpus.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_xml_corpus executable>
#   -DFIXTURES=<fixtures root holding xml/corpus.txt, written in place>
# Every row is captured, whether or not an earlier one failed, and the rows
# whose capture failed are named at the end with a non-zero status.  The
# .native inputs, the documents and corpus.txt are not written.

foreach(_arg CHECKER FIXTURES)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "xml_corpus_regen: -D${_arg} is required")
    endif()
endforeach()

# The rows of corpus.txt: the first word of each line that is not a comment.
file(READ "${FIXTURES}/xml/corpus.txt" _text)
string(REGEX REPLACE "#[^\n]*" "" _text "${_text}")
string(REPLACE "\n" ";" _rows "${_text}")
set(_names)
foreach(_row IN LISTS _rows)
    string(STRIP "${_row}" _row)
    if(_row STREQUAL "")
        continue()
    endif()
    string(REGEX MATCH "^[^ \t]+" _name "${_row}")
    list(APPEND _names "${_name}")
endforeach()

set(_failed)
foreach(_name IN LISTS _names)
    execute_process(COMMAND "${CHECKER}" --write "${FIXTURES}" "${_name}"
                    RESULT_VARIABLE _result
                    OUTPUT_VARIABLE _output
                    ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(STATUS "xml_corpus_regen: ${_name} failed (status ${_result})\n${_output}")
        list(APPEND _failed "${_name}")
    endif()
endforeach()

list(LENGTH _names _total)
list(LENGTH _failed _nfailed)
if(_nfailed)
    string(REPLACE ";" " " _failed "${_failed}")
    message(FATAL_ERROR
            "xml_corpus_regen: ${_nfailed} of ${_total} rows failed: ${_failed}")
endif()
message(STATUS "xml_corpus_regen: every one of the ${_total} rows is captured")
