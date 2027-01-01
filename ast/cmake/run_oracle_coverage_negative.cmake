# Negative test for check_transform_oracle --corpus.
#
# Runs the checker on an oracle with a --corpus that names fixtures the oracle
# does not cover, and requires it to fail and to report each such fixture as
# NOSECTION.  Without this the coverage check could pass by never scanning.
#
# Arguments: -DCHECKER=<check_transform_oracle> -DROOT=<fixture root>
#            -DORACLE=<oracle file> -DOVERRIDES=<overrides file>
#            -DCORPUS_ROOT=<tree to scan> -DCORPUS=<SUBDIR:SUFFIX>
#            -DEXPECT=<regex the diagnostics must match>
foreach(_v CHECKER ROOT ORACLE OVERRIDES CORPUS_ROOT CORPUS EXPECT)
    if(NOT DEFINED ${_v})
        message(FATAL_ERROR "${_v} is not set")
    endif()
endforeach()

execute_process(
    COMMAND "${CHECKER}" "${ROOT}" "${ORACLE}" "${OVERRIDES}"
            --corpus-root "${CORPUS_ROOT}" --corpus "${CORPUS}"
    RESULT_VARIABLE _rc
    OUTPUT_VARIABLE _out
    ERROR_VARIABLE _err)

if(_rc EQUAL 0)
    message(FATAL_ERROR
        "check_transform_oracle passed although corpus ${CORPUS} has fixtures "
        "with no section in ${ORACLE}")
endif()
if(NOT _err MATCHES "${EXPECT}")
    message(FATAL_ERROR
        "check_transform_oracle failed but did not report the uncovered fixture; "
        "expected stderr to match '${EXPECT}', got:\n${_err}")
endif()
message(STATUS "checker exit ${_rc}; uncovered fixture reported as expected")
