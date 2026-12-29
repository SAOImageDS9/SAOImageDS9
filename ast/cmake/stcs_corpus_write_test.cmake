# Check the --write mode of check_stcs_corpus: capturing a row from its
# .stcs document alone reproduces every committed expectation file of that
# row by the checker's own rule (compare_dumps --astequal --single-space, so
# that the last-digit drift of libm between platforms is not a difference
# but anything else is), writes no file the committed corpus lacks, removes the
# expectation files that no longer apply (those of a read beside a document
# that fails, and the reverse), and writes nothing for a name that has no
# row.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_stcs_corpus executable>
#   -DCOMPARE=<compare_dumps executable>
#   -DSRC=<fixtures root holding the committed stcs/ corpus>
#   -DWORK=<scratch directory>
# The rows checked are one that says "indent", one that writes nothing and
# has a .write-warnings file, and one whose read fails and has an .error
# file.  The .moc files come from elsewhere and are never written.

foreach(_arg CHECKER COMPARE SRC WORK)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "stcs_corpus_write: -D${_arg} is required")
    endif()
endforeach()

set(_rows adass2010-figure1 timeinterval-allsky convex)

file(REMOVE_RECURSE "${WORK}/stcs")
file(MAKE_DIRECTORY "${WORK}/stcs")
file(COPY "${SRC}/stcs/corpus.txt" DESTINATION "${WORK}/stcs")
foreach(_name IN LISTS _rows)
    file(COPY "${SRC}/stcs/${_name}.stcs" DESTINATION "${WORK}/stcs")
endforeach()
# Stale expectations the captures must remove: a file of a read beside a
# document whose read fails, and beside documents that read an .error file,
# a .write-warnings file for writes that warn of nothing, and an .out-indent
# file for a row that does not say indent.
set(_stale
    convex.native
    adass2010-figure1.error
    adass2010-figure1.write-warnings
    timeinterval-allsky.out-indent)
foreach(_file IN LISTS _stale)
    file(WRITE "${WORK}/stcs/${_file}" "stale\n")
endforeach()

foreach(_name IN LISTS _rows)
    execute_process(COMMAND "${CHECKER}" --write "${WORK}" "${_name}"
                    RESULT_VARIABLE _result
                    OUTPUT_VARIABLE _output
                    ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR
                "stcs_corpus_write: capturing ${_name} exited with "
                "${_result}\n${_output}")
    endif()

    file(GLOB _committed RELATIVE "${SRC}/stcs" "${SRC}/stcs/${_name}.*")
    foreach(_file IN LISTS _committed)
        if(_file MATCHES "\\.moc$")
            continue()
        endif()
        if(NOT EXISTS "${WORK}/stcs/${_file}")
            message(FATAL_ERROR
                    "stcs_corpus_write: capturing ${_name} did not write "
                    "${_file}")
        endif()
        execute_process(COMMAND "${COMPARE}" --astequal --single-space
                                "${SRC}/stcs/${_file}" "${WORK}/stcs/${_file}"
                        RESULT_VARIABLE _differs
                        OUTPUT_VARIABLE _output
                        ERROR_VARIABLE _output)
        if(_differs)
            message(FATAL_ERROR
                    "stcs_corpus_write: the captured ${_file} differs from "
                    "the committed file\n${_output}")
        endif()
    endforeach()

    file(GLOB _captured RELATIVE "${WORK}/stcs" "${WORK}/stcs/${_name}.*")
    foreach(_file IN LISTS _captured)
        if(NOT EXISTS "${SRC}/stcs/${_file}")
            message(FATAL_ERROR
                    "stcs_corpus_write: capturing ${_name} wrote ${_file}, "
                    "which the committed corpus lacks")
        endif()
    endforeach()
endforeach()

foreach(_file IN LISTS _stale)
    if(EXISTS "${WORK}/stcs/${_file}")
        message(FATAL_ERROR
                "stcs_corpus_write: the stale ${_file} was not removed")
    endif()
endforeach()

file(GLOB _before "${WORK}/stcs/*")
execute_process(COMMAND "${CHECKER}" --write "${WORK}" no-such-row
                RESULT_VARIABLE _result
                OUTPUT_VARIABLE _output
                ERROR_VARIABLE _output)
if(NOT _result EQUAL 2)
    message(FATAL_ERROR
            "stcs_corpus_write: expected exit status 2 for a name without a "
            "row, got ${_result}\n${_output}")
endif()
file(GLOB _after "${WORK}/stcs/*")
if(NOT _before STREQUAL _after)
    message(FATAL_ERROR
            "stcs_corpus_write: capturing a name without a row changed the "
            "files in ${WORK}/stcs")
endif()
message(STATUS
        "stcs_corpus_write: the capture reproduces the committed files by the checker's rule")
