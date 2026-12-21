# extra checks in debug builds: the program stops at the first memory error or
# undefined behaviour and prints where it happened.
option(DSE_ENABLE_SANITIZERS "check for memory errors in debug builds" ON)

if(DSE_ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT MSVC)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()
