#include "wave_solver.h"

// how strongly neighbours pull on each other: (wave speed * time step / grid step)^2.
// above 0.5 the heights would grow without end.
#define PULL 0.25

bool dse_wave_create(dse_wave *w, int rows, int columns) {
    bool previous_ok = dse_matrix_create(&w->previous, rows, columns);
    bool current_ok = dse_matrix_create(&w->current, rows, columns);
    bool next_ok = dse_matrix_create(&w->next, rows, columns);
    bool all_ok = previous_ok && current_ok && next_ok;
    if (!all_ok) {
        dse_wave_destroy(w);
    }
    return all_ok;
}

void dse_wave_destroy(dse_wave *w) {
    dse_matrix_destroy(&w->previous);
    dse_matrix_destroy(&w->current);
    dse_matrix_destroy(&w->next);
}

double dse_wave_get_height(const dse_wave *w, int row, int column) {
    return dse_matrix_get(&w->current, row, column);
}

bool dse_wave_set_height(dse_wave *w, int row, int column, double height) {
    if (row < 1 || row > w->current.rows - 2 || column < 1 || column > w->current.columns - 2) {
        return false;
    }
    // the same height at both moments means the point is not moving yet.
    dse_matrix_set(&w->previous, row, column, height);
    dse_matrix_set(&w->current, row, column, height);
    return true;
}

void dse_wave_step(dse_wave *w) {
    const dse_matrix *now = &w->current;
    for (int row = 1; row < now->rows - 1; row++) {
        for (int column = 1; column < now->columns - 1; column++) {
            double height = dse_matrix_get(now, row, column);
            double before = dse_matrix_get(&w->previous, row, column);
            double neighbours = dse_matrix_get(now, row - 1, column) + dse_matrix_get(now, row + 1, column)
                                + dse_matrix_get(now, row, column - 1) + dse_matrix_get(now, row, column + 1);
            // keep moving as before, plus the pull towards the neighbours.
            double after = height + (height - before) + PULL * (neighbours - 4.0 * height);
            dse_matrix_set(&w->next, row, column, after);
        }
    }
    // next becomes current, current becomes previous, and the oldest table is reused.
    dse_matrix oldest = w->previous;
    w->previous = w->current;
    w->current = w->next;
    w->next = oldest;
}
