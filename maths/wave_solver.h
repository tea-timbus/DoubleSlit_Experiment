#ifndef DSE_MATHS_WAVE_SOLVER_H
#define DSE_MATHS_WAVE_SOLVER_H

#include "matrix.h"

#include <stdbool.h>

// a water surface: a table with the height of every point. 0 is calm water.
// the next heights depend on the last two moments, so we keep three tables.
typedef struct {
    dse_matrix previous;
    dse_matrix current;
    dse_matrix next;
} dse_wave;

// makes a calm surface. every surface that was created must be destroyed at the end.
// returns false if a size is not positive or there is not enough memory.
bool dse_wave_create(dse_wave *w, int rows, int columns);

// gives the memory back.
void dse_wave_destroy(dse_wave *w);

// the height of one point. returns nan if there is no such point.
double dse_wave_get_height(const dse_wave *w, int row, int column);

// moves one point to a new height.
// returns false on the edge, which is always 0, and outside the surface.
bool dse_wave_set_height(dse_wave *w, int row, int column, double height);

// moves the whole surface one small step forward in time.
void dse_wave_step(dse_wave *w);

#endif
