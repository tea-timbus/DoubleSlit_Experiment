#include "units.h"

#include <math.h>
#include <stdio.h>

void dse_length_text(double metres, char *text, int size) {
    if (size <= 0) {
        return; // no room for anything
    }
    if (!isfinite(metres)) {
        snprintf(text, (size_t)size, "?");
        return;
    }
    // a length that would round to 1000 of a unit is shown in the next bigger unit.
    double length = fabs(metres);
    if (length >= 0.9995) {
        snprintf(text, (size_t)size, "%.3g m", metres);
    } else if (length >= 0.9995e-3) {
        snprintf(text, (size_t)size, "%.3g mm", metres * 1e3);
    } else if (length >= 0.9995e-6) {
        snprintf(text, (size_t)size, "%.3g um", metres * 1e6);
    } else {
        snprintf(text, (size_t)size, "%.3g nm", metres * 1e9);
    }
}
