# raylib opens the window and draws. cmake downloads it, so there is nothing to install.
include(FetchContent)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM
)
# raygui adds sliders, buttons and checkboxes to raylib. it is a single header file.
FetchContent_Declare(
        raygui
        URL https://github.com/raysan5/raygui/archive/refs/tags/5.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM
)
FetchContent_MakeAvailable(raylib raygui)

# raylib and glfw (which raylib uses to open the window) are not our code:
# hide their compiler warnings, so that ours are easy to see.
if(NOT MSVC)
    target_compile_options(raylib PRIVATE -w)
    target_compile_options(glfw PRIVATE -w)
endif()

# the program itself. the target is called dse_gui, the file double_slit.
add_executable(dse_gui
        main.c
        panel.c
        view3d.c
        help.c
)
set_target_properties(dse_gui PROPERTIES OUTPUT_NAME double_slit)
target_include_directories(dse_gui SYSTEM PRIVATE ${raygui_SOURCE_DIR}/src)
target_link_libraries(dse_gui PRIVATE dse_services raylib)
dse_enable_warnings(dse_gui)
