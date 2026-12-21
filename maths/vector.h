#ifndef DSE_MATHS_VECTOR_H
#define DSE_MATHS_VECTOR_H

#include <stdbool.h>

// a list of numbers. its size is chosen while the program runs.
// every vector that was created must be destroyed at the end.
typedef struct {
    int size;
    double *values;
} dse_vector;

// makes a vector filled with zeros.
// returns false if size is not positive or there is not enough memory.
bool dse_vector_create(dse_vector *v, int size);

// gives the memory back and leaves the vector empty.
void dse_vector_destroy(dse_vector *v);

// reads one value. positions start at 0. returns nan if there is no such position.
double dse_vector_get(const dse_vector *v, int index);

// changes one value. returns false if there is no such position.
bool dse_vector_set(dse_vector *v, int index, double value);

// result = a + b. returns false if the three sizes are not the same.
bool dse_vector_add(const dse_vector *a, const dse_vector *b, dse_vector *result);

// multiplies every value by factor.
void dse_vector_scale(dse_vector *v, double factor);

// the sum of a[i] * b[i]. returns nan if the sizes are not the same.
double dse_vector_dot(const dse_vector *a, const dse_vector *b);

#endif
