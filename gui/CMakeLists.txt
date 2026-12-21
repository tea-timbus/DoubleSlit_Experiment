# the program itself. the target is called dse_gui, the file double_slit.
add_executable(dse_gui
        src/main.c
)
set_target_properties(dse_gui PROPERTIES OUTPUT_NAME double_slit)
dse_enable_warnings(dse_gui)
