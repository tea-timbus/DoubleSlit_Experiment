cmake_minimum_required(VERSION 3.25)
project(DoubleSlitExperiment VERSION 0.1.0 LANGUAGES C)

# standard c17, without compiler-specific extras.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)

add_subdirectory(maths)
add_subdirectory(services)
add_subdirectory(gui)

enable_testing()
add_subdirectory(tests)
