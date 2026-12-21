#ifndef DSE_MATHS_COMPARE_H
#define DSE_MATHS_COMPARE_H

#include <stdbool.h>

// returns true if a and b are equal up to the given tolerance:
// |a - b| <= tolerance * max(1, |a|, |b|).
// returns false if a or b is nan, or if the tolerance is negative, nan or infinite.
bool dse_nearly_equal(double a, double b, double tolerance);

#endif
