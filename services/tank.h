#ifndef DSE_SERVICES_TANK_H
#define DSE_SERVICES_TANK_H

#include "settings.h"
#include "wave_solver.h"

#include <stdbool.h>

// the tank is a square of DSE_TANK_SIZE x DSE_TANK_SIZE points.
#define DSE_TANK_SIZE 151
// the row where a wave maker moves up and down, and the row of the wall with the slits.
// the waves travel from the wave maker towards the wall, so along the rows.
// the wave maker sits inside the soft edge of the water on purpose: waves that bounce back
// from the wall fade there, instead of bouncing between the wall and the wave maker
// and growing higher and higher, like an echo.
#define DSE_TANK_SOURCE_ROW 5
#define DSE_TANK_WALL_ROW 40
// how many points one wave is long with the default light, and how many points
// there are between the middles of two slits.
#define DSE_TANK_WAVELENGTH 10.0
#define DSE_TANK_SLIT_DISTANCE 20.0

// a ripple tank: water with a wall across it that has the slits in it.
// it is a model, not real size: real slits are hundreds of waves apart, which would need far
// too many points. so the slits are always 2 default waves apart, and the settings change
// how many slits there are, how wide they are compared with that distance, and,
// for light, how long the waves are compared with the default light.
typedef struct {
    dse_wave surface;
    double wavelength; // how many points one wave is long
    int time;          // how many steps have been made
} dse_tank;

// makes calm water with the wall and the slits from the settings.
// every tank that was created must be destroyed at the end, even if this failed.
// returns false if the settings do not pass dse_settings_check or there is not enough memory.
bool dse_tank_create(dse_tank *t, const dse_settings *s);

// gives the memory back.
void dse_tank_destroy(dse_tank *t);

// moves the wave maker and then the whole water one small step forward in time.
void dse_tank_step(dse_tank *t);

// the height of the water at one point. returns nan if there is no such point.
double dse_tank_height(const dse_tank *t, int row, int column);

// true if the point is a wall: the wall with the slits, or the border of the tank.
bool dse_tank_is_wall(const dse_tank *t, int row, int column);

#endif
