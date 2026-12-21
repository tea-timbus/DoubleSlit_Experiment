#include "complex_number.h"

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
