# Check the --write mode of check_xml_corpus: capturing a row from its input
# alone reproduces every committed expectation file of that row by the
# checker's own rule (compare_dumps --astequal --single-space, so that the
# last-digit drift of libm between platforms is not a difference but
# anything else is), writes no file the committed corpus lacks, removes the
# expectation files the name would have as a row of another kind, and the
# .<k>.native files of a wrapped row beyond its n, and writes nothing for a
# name that has no row.
#
# Run with cmake -P and the arguments
#   -DCHECKER=<check_xml_corpus executable>
#   -DCOMPARE=<compare_dumps executable>
#   -DSRC=<fixtures root holding the committed xml/ corpus>
#   -DWORK=<scratch directory>
# The rows checked are one of each kind: an object row, a rejected row and
# a wrapped row.

foreach(_arg CHECKER COMPARE SRC WORK)
    if(NOT DEFINED ${_arg})
        message(FATAL_ERROR "xml_corpus_write: -D${_arg} is required")
    endif()
endforeach()

# Each row with the subdirectory of xml/ its files are in and the input the
# capture starts from.
set(_rows frameset unknown-element two-objects)
set(_dir_frameset "")
set(_input_frameset "frameset.native")
set(_dir_unknown-element "rejected/")
set(_input_unknown-element "unknown-element.xml")
set(_dir_two-objects "wrapped/")
set(_input_two-objects "two-objects.xml")

file(REMOVE_RECURSE "${WORK}/xml")
file(MAKE_DIRECTORY "${WORK}/xml/rejected" "${WORK}/xml/wrapped")
file(COPY "${SRC}/xml/corpus.txt" DESTINATION "${WORK}/xml")
foreach(_name IN LISTS _rows)
    file(COPY "${SRC}/xml/${_dir_${_name}}${_input_${_name}}"
         DESTINATION "${WORK}/xml/${_dir_${_name}}")
endforeach()
# Stale expectations the captures must remove: the files each name would
# have as a row of another kind, and an Object of a wrapped row beyond its
# n.
set(_stale
    rejected/frameset.error
    wrapped/frameset.1.native
    unknown-element.plain.xml
    wrapped/unknown-element.1.native
    two-objects.indent.xml
    rejected/two-objects.error
    wrapped/two-objects.3.native)
foreach(_file IN LISTS _stale)
    file(WRITE "${WORK}/xml/${_file}" "stale\n")
endforeach()

foreach(_name IN LISTS _rows)
    set(_dir "${_dir_${_name}}")
    execute_process(COMMAND "${CHECKER}" --write "${WORK}" "${_name}"
                    RESULT_VARIABLE _result
                    OUTPUT_VARIABLE _output
                    ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR
                "xml_corpus_write: capturing ${_name} exited with "
                "${_result}\n${_output}")
    endif()

    file(GLOB _committed RELATIVE "${SRC}/xml/${_dir}"
         "${SRC}/xml/${_dir}${_name}.*")
    foreach(_file IN LISTS _committed)
        if(NOT EXISTS "${WORK}/xml/${_dir}${_file}")
            message(FATAL_ERROR
                    "xml_corpus_write: capturing ${_name} did not write "
                    "${_dir}${_file}")
        endif()
        if(_file STREQUAL "${_input_${_name}}")
            continue()
        endif()
        execute_process(COMMAND "${COMPARE}" --astequal --single-space
                                "${SRC}/xml/${_dir}${_file}"
                                "${WORK}/xml/${_dir}${_file}"
                        RESULT_VARIABLE _differs
                        OUTPUT_VARIABLE _output
                        ERROR_VARIABLE _output)
        if(_differs)
            message(FATAL_ERROR
                    "xml_corpus_write: the captured ${_dir}${_file} differs "
                    "from the committed file\n${_output}")
        endif()
    endforeach()

    file(GLOB _captured RELATIVE "${WORK}/xml/${_dir}"
         "${WORK}/xml/${_dir}${_name}.*")
    foreach(_file IN LISTS _captured)
        if(NOT EXISTS "${SRC}/xml/${_dir}${_file}")
            message(FATAL_ERROR
                    "xml_corpus_write: capturing ${_name} wrote ${_dir}${_file}, "
                    "which the committed corpus lacks")
        endif()
    endforeach()
endforeach()

foreach(_file IN LISTS _stale)
    if(EXISTS "${WORK}/xml/${_file}")
        message(FATAL_ERROR
                "xml_corpus_write: the stale ${_file} was not removed")
    endif()
endforeach()

file(GLOB_RECURSE _before "${WORK}/xml/*")
execute_process(COMMAND "${CHECKER}" --write "${WORK}" no-such-row
                RESULT_VARIABLE _result
                OUTPUT_VARIABLE _output
                ERROR_VARIABLE _output)
if(NOT _result EQUAL 2)
    message(FATAL_ERROR
            "xml_corpus_write: expected exit status 2 for a name without a "
            "row, got ${_result}\n${_output}")
endif()
file(GLOB_RECURSE _after "${WORK}/xml/*")
if(NOT _before STREQUAL _after)
    message(FATAL_ERROR
            "xml_corpus_write: capturing a name without a row changed the "
            "files in ${WORK}/xml")
endif()
message(STATUS
        "xml_corpus_write: the capture reproduces the committed files by the checker's rule")
