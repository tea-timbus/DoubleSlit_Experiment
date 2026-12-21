#include "complex_number.h"

#include <math.h>

dse_complex dse_complex_add(dse_complex a, dse_complex b) {
    dse_complex result = {a.re + b.re, a.im + b.im};
    return result;
}

dse_complex dse_complex_subtract(dse_complex a, dse_complex b) {
    dse_complex result = {a.re - b.re, a.im - b.im};
    return result;
}

// (a.re + a.im i)(b.re + b.im i), multiplied out using i * i = -1.
dse_complex dse_complex_multiply(dse_complex a, dse_complex b) {
    dse_complex result = {
            a.re * b.re - a.im * b.im,
            a.re * b.im + a.im * b.re
    };
    return result;
}

dse_complex dse_complex_conjugate(dse_complex z) {
    dse_complex result = {z.re, -z.im};
    return result;
}

double dse_complex_length_squared(dse_complex z) {
    return z.re * z.re + z.im * z.im;
}

double dse_complex_length(dse_complex z) {
    return sqrt(dse_complex_length_squared(z));
}

// a / b = a * conjugate(b) / |b|^2, so we only divide by an ordinary number.
bool dse_complex_divide(dse_complex a, dse_complex b, dse_complex *result) {
    double divisor = dse_complex_length_squared(b);
    if (!isnormal(divisor)) {
        return false; // zero, nan, infinity, or too tiny to be exact
    }
    dse_complex top = dse_complex_multiply(a, dse_complex_conjugate(b));
    result->re = top.re / divisor;
    result->im = top.im / divisor;
    return true;
}

dse_complex dse_complex_from_polar(double length, double angle) {
    dse_complex result = {length * cos(angle), length * sin(angle)};
    return result;
}

double dse_complex_angle(dse_complex z) {
    return atan2(z.im, z.re);
}
