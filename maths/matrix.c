#include "matrix.h"

#include <math.h>
#include <stdlib.h>

static bool is_inside(const dse_matrix *m, int row, int column) {
    return row >= 0 && row < m->rows && column >= 0 && column < m->columns;
}

// where a place in the table is in the list: skip the full rows above it, then move right.
static size_t position(const dse_matrix *m, int row, int column) {
    return (size_t)row * (size_t)m->columns + (size_t)column;
}

bool dse_matrix_create(dse_matrix *m, int rows, int columns) {
    m->rows = 0;
    m->columns = 0;
    m->values = NULL;
    if (rows <= 0 || columns <= 0) {
        return false;
    }
    m->values = calloc((size_t)rows * (size_t)columns, sizeof(double));
    if (m->values != NULL) {
        m->rows = rows;
        m->columns = columns;
    }
    return m->values != NULL;
}

void dse_matrix_destroy(dse_matrix *m) {
    free(m->values);
    m->values = NULL;
    m->rows = 0;
    m->columns = 0;
}

double dse_matrix_get(const dse_matrix *m, int row, int column) {
    if (!is_inside(m, row, column)) {
        return NAN;
    }
    return m->values[position(m, row, column)];
}

bool dse_matrix_set(dse_matrix *m, int row, int column, double value) {
    if (!is_inside(m, row, column)) {
        return false;
    }
    m->values[position(m, row, column)] = value;
    return true;
}

bool dse_matrix_multiply_vector(const dse_matrix *m, const dse_vector *v, dse_vector *result) {
    if (m->columns != v->size || m->rows != result->size || result->values == v->values) {
        return false;
    }
    for (int row = 0; row < m->rows; row++) {
        double sum = 0.0;
        for (int i = 0; i < m->columns; i++) {
            sum += dse_matrix_get(m, row, i) * dse_vector_get(v, i);
        }
        dse_vector_set(result, row, sum);
    }
    return true;
}

bool dse_matrix_multiply(const dse_matrix *a, const dse_matrix *b, dse_matrix *result) {
    if (a->columns != b->rows || a->rows != result->rows || b->columns != result->columns) {
        return false;
    }
    if (result->values == a->values || result->values == b->values) {
        return false;
    }
    for (int row = 0; row < a->rows; row++) {
        for (int column = 0; column < b->columns; column++) {
            double sum = 0.0;
            for (int i = 0; i < a->columns; i++) {
                sum += dse_matrix_get(a, row, i) * dse_matrix_get(b, i, column);
            }
            dse_matrix_set(result, row, column, sum);
        }
    }
    return true;
}
