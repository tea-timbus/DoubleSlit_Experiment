# the services layer: the physics of the experiment. it only uses the maths layer.
add_library(dse_services STATIC
        physics.c
        settings.c
        pattern.c
        screen.c
        particles.c
        units.c
        hits.c
        tank.c
)
target_include_directories(dse_services PUBLIC .)
target_link_libraries(dse_services PUBLIC dse_maths)
dse_enable_warnings(dse_services)
