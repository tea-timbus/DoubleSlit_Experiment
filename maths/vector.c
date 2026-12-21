#include "vector.h"

#include <math.h>
#include <stdlib.h>

bool dse_vector_create(dse_vector *v, int size) {
    v->size = 0;
    v->values = NULL;
    if (size <= 0) {
        return false;
    }
    v->values = calloc((size_t)size, sizeof(double));
    if (v->values != NULL) {
        v->size = size;
    }
    return v->values != NULL;
}

void dse_vector_destroy(dse_vector *v) {
    free(v->values);
    v->values = NULL;
    v->size = 0;
}

double dse_vector_get(const dse_vector *v, int index) {
    if (index < 0 || index >= v->size) {
        return NAN;
    }
    return v->values[index];
}

bool dse_vector_set(dse_vector *v, int index, double value) {
    if (index < 0 || index >= v->size) {
        return false;
    }
    v->values[index] = value;
    return true;
}

bool dse_vector_add(const dse_vector *a, const dse_vector *b, dse_vector *result) {
    if (a->size != b->size || a->size != result->size) {
        return false;
    }
    for (int i = 0; i < a->size; i++) {
        result->values[i] = a->values[i] + b->values[i];
    }
    return true;
}

void dse_vector_scale(dse_vector *v, double factor) {
    for (int i = 0; i < v->size; i++) {
        v->values[i] *= factor;
    }
}

double dse_vector_dot(const dse_vector *a, const dse_vector *b) {
    if (a->size != b->size) {
        return NAN;
    }
    double sum = 0.0;
    for (int i = 0; i < a->size; i++) {
        sum += a->values[i] * b->values[i];
    }
    return sum;
}
