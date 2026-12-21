# tests for the maths layer, one small program per module.
add_executable(compare_test compare_test.c)
target_link_libraries(compare_test PRIVATE dse_maths unity)
dse_enable_warnings(compare_test)
add_test(NAME compare_test COMMAND compare_test)
set_tests_properties(compare_test PROPERTIES LABELS maths)
