#ifndef DSE_MATHS_COMPLEX_NUMBER_H
#define DSE_MATHS_COMPLEX_NUMBER_H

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

#endif
