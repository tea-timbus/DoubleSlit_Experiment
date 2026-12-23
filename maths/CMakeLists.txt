# our own maths library. it does not depend on any other part of the project.
add_library(dse_maths STATIC
        compare.c
        complex_number.c
        vector.c
        matrix.c
        wave_solver.c
        random.c
)
target_include_directories(dse_maths PUBLIC .)
dse_enable_warnings(dse_maths)

# on linux the standard maths functions live in a separate library called m.
if(UNIX)
    target_link_libraries(dse_maths PUBLIC m)
endif()
