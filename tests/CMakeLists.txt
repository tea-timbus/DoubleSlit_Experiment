# unity is the c test framework. cmake downloads it, so there is nothing to install.
include(FetchContent)
FetchContent_Declare(
        unity
        URL https://github.com/ThrowTheSwitch/Unity/archive/refs/tags/v2.7.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM
)
FetchContent_MakeAvailable(unity)

# lets unity compare numbers of type double.
target_compile_definitions(unity PUBLIC UNITY_INCLUDE_DOUBLE)

add_subdirectory(maths)
add_subdirectory(services)
add_subdirectory(integration)
