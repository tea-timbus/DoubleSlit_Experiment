#include "wave_solver.h"

#include <math.h>

// how strongly neighbours pull on each other: (wave speed * time step / grid step)^2.
// above 0.5 the heights would grow without end.
#define PULL 0.25

// the soft edge: how many points wide it is, and how strong the friction gets.
#define EDGE_WIDTH 20
#define EDGE_FRICTION 0.3

// how much motion a point keeps, from its distance to the nearest border.
static double keep_near_edge(int distance) {
    if (distance == 0) {
        return 0.0; // the border itself is a wall
    }
    if (distance >= EDGE_WIDTH) {
        return 1.0;
    }
    double closeness = (double)(EDGE_WIDTH - distance) / EDGE_WIDTH;
    return 1.0 - EDGE_FRICTION * closeness * closeness;
}

bool dse_wave_create(dse_wave *w, int rows, int columns) {
    bool previous_ok = dse_matrix_create(&w->previous, rows, columns);
    bool current_ok = dse_matrix_create(&w->current, rows, columns);
    bool next_ok = dse_matrix_create(&w->next, rows, columns);
    bool keep_ok = dse_matrix_create(&w->keep, rows, columns);
    if (!previous_ok || !current_ok || !next_ok || !keep_ok) {
        dse_wave_destroy(w);
        return false;
    }
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            int to_top_or_bottom = row < rows - 1 - row ? row : rows - 1 - row;
            int to_side = column < columns - 1 - column ? column : columns - 1 - column;
            int distance = to_top_or_bottom < to_side ? to_top_or_bottom : to_side;
            dse_matrix_set(&w->keep, row, column, keep_near_edge(distance));
        }
    }
    return true;
}

void dse_wave_destroy(dse_wave *w) {
    dse_matrix_destroy(&w->previous);
    dse_matrix_destroy(&w->current);
    dse_matrix_destroy(&w->next);
    dse_matrix_destroy(&w->keep);
}

double dse_wave_get_height(const dse_wave *w, int row, int column) {
    return dse_matrix_get(&w->current, row, column);
}

bool dse_wave_set_height(dse_wave *w, int row, int column, double height) {
    double keep = dse_matrix_get(&w->keep, row, column);
    if (isnan(keep) || keep == 0.0) {
        return false; // outside, or a wall
    }
    // the same height at both moments means the point is not moving yet.
    dse_matrix_set(&w->previous, row, column, height);
    dse_matrix_set(&w->current, row, column, height);
    return true;
}

bool dse_wave_set_wall(dse_wave *w, int row, int column) {
    dse_matrix_set(&w->previous, row, column, 0.0);
    dse_matrix_set(&w->current, row, column, 0.0);
    dse_matrix_set(&w->next, row, column, 0.0);
    return dse_matrix_set(&w->keep, row, column, 0.0);
}

void dse_wave_step(dse_wave *w) {
    const dse_matrix *now = &w->current;
    for (int row = 1; row < now->rows - 1; row++) {
        for (int column = 1; column < now->columns - 1; column++) {
            double keep = dse_matrix_get(&w->keep, row, column);
            if (keep == 0.0) {
                continue; // a wall never moves
            }
            double height = dse_matrix_get(now, row, column);
            double before = dse_matrix_get(&w->previous, row, column);
            double neighbours = dse_matrix_get(now, row - 1, column) + dse_matrix_get(now, row + 1, column)
                                + dse_matrix_get(now, row, column - 1) + dse_matrix_get(now, row, column + 1);
            // keep moving as before, plus the pull towards the neighbours.
            double after = height + keep * (height - before) + PULL * (neighbours - 4.0 * height);
            dse_matrix_set(&w->next, row, column, after);
        }
    }
    // next becomes current, current becomes previous, and the oldest table is reused.
    dse_matrix oldest = w->previous;
    w->previous = w->current;
    w->current = w->next;
    w->next = oldest;
}
