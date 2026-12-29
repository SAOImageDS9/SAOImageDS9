# Performance benchmarks.  These are built with the tests so that they keep
# compiling, but a benchmark is not a test: run it by hand from the build
# tree, e.g. "perf/bench_transform --markdown".  See perf/README.md.

set(PERF_INCLUDES
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
    "${CMAKE_CURRENT_SOURCE_DIR}/../src"
    "${CMAKE_BINARY_DIR}"
    "${CMAKE_BINARY_DIR}/src"
)

set(PERF_LIBS
    ast
    $<LINK_LIBRARY:WHOLE_ARCHIVE,ast_err-static>
    $<LINK_LIBRARY:WHOLE_ARCHIVE,ast_grf_2.0-static>
    $<LINK_LIBRARY:WHOLE_ARCHIVE,ast_grf_3.2-static>
    $<LINK_LIBRARY:WHOLE_ARCHIVE,ast_grf_5.6-static>
    $<LINK_LIBRARY:WHOLE_ARCHIVE,ast_grf3d-static>
    m
)

foreach(name bench_frameset bench_lock bench_survey bench_transform)
    add_executable(${name} ${name}.c)
    target_include_directories(${name} PRIVATE ${PERF_INCLUDES})
    target_link_libraries(${name} PRIVATE ${PERF_LIBS})
    target_compile_definitions(${name} PRIVATE HAVE_CONFIG_H)
    # Match the warning/sanitizer/coverage flags applied to the rest of the
    # build so the benchmark links correctly against a sanitizer-instrumented
    # libast.
    ast_apply_dev_options(${name})
endforeach()

# Smoke tests that the benchmarks still run, with as few points and
# repetitions as possible.  They say nothing about speed.
add_test(NAME bench_transform_smoke
         COMMAND bench_transform -N 16 -r 1
                 -o "${CMAKE_CURRENT_BINARY_DIR}/bench_smoke.csv")
add_test(NAME bench_survey_smoke
         COMMAND bench_survey -N 1 -r 1
                 -o "${CMAKE_CURRENT_BINARY_DIR}/bench_survey_smoke.csv")
set(PERF_SMOKE_TESTS bench_transform_smoke bench_survey_smoke)

# One header, and one dump of a FrameSet.
set(PERF_INPUTS "${PROJECT_SOURCE_DIR}/ast_tester/fixtures/wcsconv/inputs")
if(EXISTS "${PERF_INPUTS}/sip.head" AND EXISTS "${PERF_INPUTS}/lsst2.ast")
    add_test(NAME bench_frameset_smoke
             COMMAND bench_frameset -n 4 -r 1
                     -o "${CMAKE_CURRENT_BINARY_DIR}/bench_frameset_smoke.csv"
                     "${PERF_INPUTS}/sip.head"
                     "${PERF_INPUTS}/lsst2.ast@4072,4000")
    list(APPEND PERF_SMOKE_TESTS bench_frameset_smoke)
endif()

if(AST_ENABLE_SANITIZERS)
    # AST's memory system caches freed blocks, which LeakSanitizer reports.
    set_tests_properties(${PERF_SMOKE_TESTS} PROPERTIES
        ENVIRONMENT "ASAN_OPTIONS=detect_leaks=0")
endif()
