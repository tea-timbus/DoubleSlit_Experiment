# our own maths library. it does not depend on any other part of the project.
add_library(dse_maths STATIC
        src/compare.c
)
target_include_directories(dse_maths PUBLIC include)
dse_enable_warnings(dse_maths)

# on linux the standard maths functions live in a separate library called m.
if(UNIX)
    target_link_libraries(dse_maths PUBLIC m)
endif()
