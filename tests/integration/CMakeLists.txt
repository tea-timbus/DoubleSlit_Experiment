# tests where the layers work together: settings, physics and maths in one go.
add_executable(screen_test screen_test.c)
target_link_libraries(screen_test PRIVATE dse_services unity)
dse_enable_warnings(screen_test)
add_test(NAME screen_test COMMAND screen_test)
set_tests_properties(screen_test PROPERTIES LABELS integration)
