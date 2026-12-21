#include "dse/maths/compare.h"

#include <math.h>

bool dse_nearly_equal(double a, double b, double tolerance) {
    if (!isfinite(tolerance) || tolerance < 0.0) {
        return false;
    }
    if (a == b) {
        return true; // also covers two equal infinities
    }
    if (!isfinite(a) || !isfinite(b)) {
        return false; // nan, or infinity compared with anything else
    }
    double scale = fmax(1.0, fmax(fabs(a), fabs(b)));
    return fabs(a - b) <= tolerance * scale;
}
