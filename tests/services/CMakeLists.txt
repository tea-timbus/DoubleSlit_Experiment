# tests for the services layer, one small program per module.
add_executable(physics_test physics_test.c)
target_link_libraries(physics_test PRIVATE dse_services unity)
dse_enable_warnings(physics_test)
add_test(NAME physics_test COMMAND physics_test)
set_tests_properties(physics_test PROPERTIES LABELS services)
