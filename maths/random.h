#ifndef DSE_MATHS_RANDOM_H
#define DSE_MATHS_RANDOM_H

#include <stdint.h>

// a maker of random numbers. it only looks random: the same seed always gives
// the same numbers, so tests and bugs can be repeated.
typedef struct {
    uint64_t state; // a whole number from 0 to 2^64 - 1
} dse_random;

// starts a random number maker from a seed. every seed works, 0 too.
dse_random dse_random_start(uint64_t seed);

// the next number, from 0 (included) up to 1 (not included).
double dse_random_next(dse_random *r);

#endif
