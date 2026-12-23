# tests for the services layer, one small program per module.
add_executable(physics_test physics_test.c)
target_link_libraries(physics_test PRIVATE dse_services unity)
dse_enable_warnings(physics_test)
add_test(NAME physics_test COMMAND physics_test)
set_tests_properties(physics_test PROPERTIES LABELS services)

add_executable(settings_test settings_test.c)
target_link_libraries(settings_test PRIVATE dse_services unity)
dse_enable_warnings(settings_test)
add_test(NAME settings_test COMMAND settings_test)
set_tests_properties(settings_test PROPERTIES LABELS services)

add_executable(pattern_test pattern_test.c)
target_link_libraries(pattern_test PRIVATE dse_services unity)
dse_enable_warnings(pattern_test)
add_test(NAME pattern_test COMMAND pattern_test)
set_tests_properties(pattern_test PROPERTIES LABELS services)

add_executable(particles_test particles_test.c)
target_link_libraries(particles_test PRIVATE dse_services unity)
dse_enable_warnings(particles_test)
add_test(NAME particles_test COMMAND particles_test)
set_tests_properties(particles_test PROPERTIES LABELS services)
