# tests for the maths layer, one small program per module.
add_executable(compare_test compare_test.c)
target_link_libraries(compare_test PRIVATE dse_maths unity)
dse_enable_warnings(compare_test)
add_test(NAME compare_test COMMAND compare_test)
set_tests_properties(compare_test PROPERTIES LABELS maths)

add_executable(complex_number_test complex_number_test.c)
target_link_libraries(complex_number_test PRIVATE dse_maths unity)
dse_enable_warnings(complex_number_test)
add_test(NAME complex_number_test COMMAND complex_number_test)
set_tests_properties(complex_number_test PROPERTIES LABELS maths)

add_executable(vector_test vector_test.c)
target_link_libraries(vector_test PRIVATE dse_maths unity)
dse_enable_warnings(vector_test)
add_test(NAME vector_test COMMAND vector_test)
set_tests_properties(vector_test PROPERTIES LABELS maths)

add_executable(matrix_test matrix_test.c)
target_link_libraries(matrix_test PRIVATE dse_maths unity)
dse_enable_warnings(matrix_test)
add_test(NAME matrix_test COMMAND matrix_test)
set_tests_properties(matrix_test PROPERTIES LABELS maths)
