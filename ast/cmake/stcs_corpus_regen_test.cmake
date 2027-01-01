# Check the recapture of a whole corpus by stcs_corpus_regen.cmake: it runs
# the checker's --write on every row of corpus.txt, goes on past a row that
# fails, and ends with a non-zero status naming the rows that failed.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_stcs_corpus executable>
#   -DCOMPARE=<compare_dumps executable>
#   -DSRC=<fixtures root holding the committed stcs/ corpus>
#   -DWORK=<scratch directory>
#   -DREGEN=<path of stcs_corpus_regen.cmake>
# The corpus recaptured has four rows, of which the first two have no
# document, so they fail; the two after them must still be captured, and
# their files must match the committed ones by the checker's own rule
# (compare_dumps --astequal --single-space).

foreach(_arg CHECKER COMPARE SRC WORK REGEN)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "stcs_corpus_regen: -D${_arg} is required")
    endif()
endforeach()

set(_missing timeinterval-allsky position)
set(_present adass2010-figure1 convex)

file(REMOVE_RECURSE "${WORK}/stcs")
file(MAKE_DIRECTORY "${WORK}/stcs")
file(WRITE "${WORK}/stcs/corpus.txt"
     "# A corpus whose first two rows have no document.\n"
     "timeinterval-allsky  moc=-  stcs=-\n"
     "position             moc=-  stcs=-\n"
     "adass2010-figure1    moc=-  stcs=yes  indent\n"
     "convex               moc=-  stcs=yes\n")
foreach(_name IN LISTS _present)
    file(COPY "${SRC}/stcs/${_name}.stcs" DESTINATION "${WORK}/stcs")
endforeach()

execute_process(COMMAND "${CMAKE_COMMAND}" -DCHECKER=${CHECKER}
                        -DFIXTURES=${WORK} -P "${REGEN}"
                RESULT_VARIABLE _result
                OUTPUT_VARIABLE _output
                ERROR_VARIABLE _output)

if(_result EQUAL 0)
    message(FATAL_ERROR
            "stcs_corpus_regen: the recapture exited 0 although two rows have "
            "no document\n${_output}")
endif()
if(NOT _output MATCHES "2 of 4 rows failed")
    message(FATAL_ERROR
            "stcs_corpus_regen: the recapture did not report 2 of 4 rows "
            "failed\n${_output}")
endif()
foreach(_name IN LISTS _missing)
    if(NOT _output MATCHES "${_name}")
        message(FATAL_ERROR
                "stcs_corpus_regen: the recapture did not name ${_name} among "
                "the rows that failed\n${_output}")
    endif()
endforeach()

foreach(_name IN LISTS _present)
    file(GLOB _committed RELATIVE "${SRC}/stcs" "${SRC}/stcs/${_name}.*")
    foreach(_file IN LISTS _committed)
        if(_file MATCHES "\\.moc$")
            continue()
        endif()
        if(NOT EXISTS "${WORK}/stcs/${_file}")
            message(FATAL_ERROR
                    "stcs_corpus_regen: ${_file} was not captured after the "
                    "rows that failed")
        endif()
        execute_process(COMMAND "${COMPARE}" --astequal --single-space
                                "${SRC}/stcs/${_file}" "${WORK}/stcs/${_file}"
                        RESULT_VARIABLE _differs
                        OUTPUT_VARIABLE _output
                        ERROR_VARIABLE _output)
        if(_differs)
            message(FATAL_ERROR
                    "stcs_corpus_regen: the captured ${_file} differs from the "
                    "committed file\n${_output}")
        endif()
    endforeach()
endforeach()
message(STATUS
        "stcs_corpus_regen: the recapture goes on past failing rows and reports them")
