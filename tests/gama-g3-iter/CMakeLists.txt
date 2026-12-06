# ------------------------------------------------------------------------
#
# gama-g3-iter: combine gama-g3 input and adjustment output files into
# the next iteration input file (smoke test)
#

set(TEST_BASE_DIR ${PROJECT_SOURCE_DIR}/tests/gama-g3-iter)
set(GAMA_G3_ITER  ${CMAKE_BINARY_DIR}/gama-g3-iter)
set(INPUT_DIR     ${TEST_BASE_DIR}/input)
set(RESULT_DIR    ${CMAKE_BINARY_DIR}/tests/gama-g3-iter/results/${PROJECT_VERSION})

file(MAKE_DIRECTORY ${RESULT_DIR})

set(INPUT_FILES
  demo-g3-03
)

foreach(test ${INPUT_FILES})

  add_test(NAME gama_g3_iter_${test}
    COMMAND ${GAMA_G3_ITER} ${INPUT_DIR}/${test}.xml
                            ${INPUT_DIR}/${test}-adj.xml
                            ${RESULT_DIR}/${test}-iter.xml)

endforeach(test)
