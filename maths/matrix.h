#ifndef DSE_MATHS_MATRIX_H
#define DSE_MATHS_MATRIX_H

#include "vector.h"

#include <stdbool.h>

// a table of numbers. every matrix that was created must be destroyed at the end.
typedef struct {
    int rows;
    int columns;
    double *values; // all rows in one list, one after another
} dse_matrix;

// makes a matrix filled with zeros.
// returns false if a size is not positive or there is not enough memory.
bool dse_matrix_create(dse_matrix *m, int rows, int columns);

// gives the memory back and leaves the matrix empty.
void dse_matrix_destroy(dse_matrix *m);

// reads one value. rows and columns start at 0. returns nan if there is no such place.
double dse_matrix_get(const dse_matrix *m, int row, int column);

// changes one value. returns false if there is no such place.
bool dse_matrix_set(dse_matrix *m, int row, int column, double value);

// result = m * v. returns false if the sizes do not fit together,
// or if result is the same vector as v.
bool dse_matrix_multiply_vector(const dse_matrix *m, const dse_vector *v, dse_vector *result);

// result = a * b. returns false if the sizes do not fit together,
// or if result is the same matrix as a or b.
bool dse_matrix_multiply(const dse_matrix *a, const dse_matrix *b, dse_matrix *result);

#endif
