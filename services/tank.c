#include "tank.h"

#include "complex_number.h"

#include <math.h>

// the middle column. the slits sit evenly around it, so the tank is the same on both sides.
#define MIDDLE (DSE_TANK_SIZE / 2)

// true if the column is inside one of the slits.
// a slit is every point closer to its middle than half the slit width.
static bool in_a_slit(int column, int count, double width) {
    for (int i = 0; i < count; i++) {
        // for 2 slits the middles are half a distance left and right of the middle, and so on.
        double middle = MIDDLE + (i - (count - 1) / 2.0) * DSE_TANK_SLIT_DISTANCE;
        if (fabs(column - middle) < width / 2.0) {
            return true;
        }
    }
    return false;
}

bool dse_tank_create(dse_tank *t, const dse_settings *s) {
    t->time = 0;
    t->wavelength = DSE_TANK_WAVELENGTH;
    // the water is made first, so destroy always has something it can give back.
    bool made = dse_wave_create(&t->surface, DSE_TANK_SIZE, DSE_TANK_SIZE);
    if (!made || dse_settings_check(s) != DSE_OK) {
        return false;
    }
    if (s->source == DSE_LIGHT) {
        t->wavelength = DSE_TANK_WAVELENGTH * s->wavelength / dse_settings_default().wavelength;
    }
    // the slit width compared with the slit distance, the same as in the settings.
    // at least 1 point, so there is always an opening, and at most the distance between slits,
    // because with one slit the width can be bigger than the distance.
    double width = DSE_TANK_SLIT_DISTANCE * s->slit_width / s->slit_distance;
    width = fmin(fmax(width, 1.0), DSE_TANK_SLIT_DISTANCE);
    for (int column = 0; column < DSE_TANK_SIZE; column++) {
        if (!in_a_slit(column, s->slit_count, width)) {
            dse_wave_set_wall(&t->surface, DSE_TANK_WALL_ROW, column);
        }
    }
    return true;
}

void dse_tank_destroy(dse_tank *t) {
    dse_wave_destroy(&t->surface);
}

void dse_tank_step(dse_tank *t) {
    // the waves move half a point in each step, so one wave takes 2 * wavelength steps.
    double steps_per_wave = 2.0 * t->wavelength;
    double height = sin(2.0 * DSE_PI * t->time / steps_per_wave);
    for (int column = 0; column < DSE_TANK_SIZE; column++) {
        dse_wave_set_height(&t->surface, DSE_TANK_SOURCE_ROW, column, height);
    }
    dse_wave_step(&t->surface);
    t->time++;
}

double dse_tank_height(const dse_tank *t, int row, int column) {
    return dse_wave_get_height(&t->surface, row, column);
}

bool dse_tank_is_wall(const dse_tank *t, int row, int column) {
    return dse_matrix_get(&t->surface.keep, row, column) == 0.0;
}
