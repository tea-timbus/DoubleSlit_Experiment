#ifndef DSE_MATHS_COMPLEX_NUMBER_H
#define DSE_MATHS_COMPLEX_NUMBER_H

#include <stdbool.h>

// a complex number re + im * i, where i * i = -1.
typedef struct {
    double re; // real part
    double im; // imaginary part
} dse_complex;

// a + b
dse_complex dse_complex_add(dse_complex a, dse_complex b);

// a - b
dse_complex dse_complex_subtract(dse_complex a, dse_complex b);

// a * b
dse_complex dse_complex_multiply(dse_complex a, dse_complex b);

// the same number with the sign of the imaginary part flipped.
dse_complex dse_complex_conjugate(dse_complex z);

// |z|^2, the length squared. for a wave this is the brightness.
double dse_complex_length_squared(dse_complex z);

// |z|, the distance from zero.
double dse_complex_length(dse_complex z);

// writes a / b into result and returns true.
// returns false and leaves result unchanged if b is zero, nan, infinite,
// or so tiny or huge that the answer could be wrong.
bool dse_complex_divide(dse_complex a, dse_complex b, dse_complex *result);

#endif
