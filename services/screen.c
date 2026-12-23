#include "screen.h"

#include "pattern.h"

#include <math.h>

double dse_screen_half_width(const dse_settings *s) {
    if (dse_settings_check(s) != DSE_OK) {
        return NAN;
    }
    // the same slits, but with the default wavelength, voltage and distance to the screen.
    dse_settings defaults = dse_settings_default();
    dse_settings reference = *s;
    reference.wavelength = defaults.wavelength;
    reference.voltage = defaults.voltage;
    reference.screen_distance = defaults.screen_distance;
    double wavelength = dse_wavelength(&reference);

    // one slit has its second dark band where slit_width * sin = 2 * wavelength.
    double sin_edge = 2.0 * wavelength / s->slit_width;
    // the fringes of many slits are wavelength / slit_distance apart.
    double sin_fringes = DSE_MAX_FRINGES * wavelength / s->slit_distance;
    if (s->slit_count > 1 && sin_fringes < sin_edge) {
        sin_edge = sin_fringes;
    }
    // very narrow slits spread the wave almost sideways, so we stop at 30 degrees.
    if (sin_edge > 0.5) {
        sin_edge = 0.5; // sin 30 degrees
    }
    // the height on the screen for this angle, by pythagoras.
    return reference.screen_distance * sin_edge / sqrt(1.0 - sin_edge * sin_edge);
}

bool dse_screen_fill(const dse_settings *s, dse_vector *screen) {
    double half_width = dse_screen_half_width(s);
    if (isnan(half_width) || screen->size < 2) {
        return false;
    }
    for (int i = 0; i < screen->size; i++) {
        double height = -half_width + 2.0 * half_width * i / (screen->size - 1);
        dse_vector_set(screen, i, dse_brightness(s, height));
    }
    return true;
}
