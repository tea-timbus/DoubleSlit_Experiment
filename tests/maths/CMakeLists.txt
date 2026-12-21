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
