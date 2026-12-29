# Check that check_stcs_corpus fails a document whose expectation text
# differs from the text the library writes, so that the tolerance it
# compares with is known to reject a real difference and not only to accept
# the last-digit drift of libm.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_stcs_corpus executable>
#   -DSRC=<staged fixtures root, holding stcs/corpus.txt>
#   -DWORK=<scratch directory>
#   -DNAME=<document name>
# Twice over, the document's files and corpus.txt are copied into
# ${WORK}/stcs and one file is altered: the .out with the trailing space of
# a line removed, then the .native with its final newline removed.  Each
# time the checker must exit with status 1 and report that the text differs
# from the altered file.

foreach(_arg CHECKER SRC WORK NAME)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "stcs_corpus_negative: -D${_arg} is required")
    endif()
endforeach()

# Run the checker on a fresh copy of the corpus in which ${NAME}.${ext} has
# had "regex" replaced by "replacement", and require it to reject the file.
function(check_rejects ext regex replacement what)
    file(REMOVE_RECURSE "${WORK}/stcs")
    file(MAKE_DIRECTORY "${WORK}/stcs")
    file(COPY "${SRC}/stcs/corpus.txt" DESTINATION "${WORK}/stcs")
    file(GLOB _files "${SRC}/stcs/${NAME}.*")
    file(COPY ${_files} DESTINATION "${WORK}/stcs")

    file(READ "${WORK}/stcs/${NAME}.${ext}" _text)
    string(REGEX REPLACE "${regex}" "${replacement}" _altered "${_text}")
    if(_altered STREQUAL _text)
        message(FATAL_ERROR
                "stcs_corpus_negative: ${NAME}.${ext} has no ${what} to remove")
    endif()
    file(WRITE "${WORK}/stcs/${NAME}.${ext}" "${_altered}")

    execute_process(COMMAND "${CHECKER}" "${WORK}" "${NAME}"
                    RESULT_VARIABLE _result
                    OUTPUT_VARIABLE _output
                    ERROR_VARIABLE _output)

    if(NOT _result EQUAL 1)
        message(FATAL_ERROR
                "stcs_corpus_negative: expected exit status 1 for ${NAME}.${ext} "
                "without its ${what}, got ${_result}\n${_output}")
    endif()
    if(NOT _output MATCHES "the text differs from ${NAME}.${ext}")
        message(FATAL_ERROR
                "stcs_corpus_negative: the checker did not report that the "
                "text differs from ${NAME}.${ext}\n${_output}")
    endif()
    message(STATUS
            "stcs_corpus_negative: ${NAME}.${ext} without its ${what} is rejected")
endfunction()

check_rejects(out " \n" "\n" "trailing space")
check_rejects(native "\n$" "" "final newline")
