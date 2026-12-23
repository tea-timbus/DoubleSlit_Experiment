#include "pattern.h"

#include "complex_number.h"
#include "physics.h"

#include <math.h>

// how many tiny points every slit is split into. more points are more exact but slower.
#define POINTS_PER_SLIT 50

double dse_wavelength(const dse_settings *s) {
    if (dse_settings_check(s) != DSE_OK) {
        return NAN;
    }
    if (s->source == DSE_LIGHT) {
        return s->wavelength;
    }
    double wavelength = NAN;
    dse_electron_wavelength(s->voltage, &wavelength); // cannot fail: the voltage was checked
    return wavelength;
}

double dse_brightness(const dse_settings *s, double height) {
    double wavelength = dse_wavelength(s);
    if (isnan(wavelength) || !isfinite(height)) {
        return NAN;
    }
    // the screen is far away compared to the slits, so all rays to this height
    // leave the slits in the same direction. this is the sine of their angle.
    double sin_angle = height / sqrt(height * height + s->screen_distance * s->screen_distance);

    dse_complex all = {0.0, 0.0}; // every wave added together
    double one_by_one = 0.0;      // the brightness of each slit added up, for the detector
    for (int slit = 0; slit < s->slit_count; slit++) {
        // where this slit starts. moving all the slits together would not change the pattern.
        double slit_start = slit * s->slit_distance;
        dse_complex this_slit = {0.0, 0.0};
        for (int point = 0; point < POINTS_PER_SLIT; point++) {
            // the points are spread evenly over the width of the slit.
            double y = slit_start + s->slit_width * (point + 0.5) / POINTS_PER_SLIT;
            // a ray from a point higher up has a shorter way by y * sin_angle,
            // and every wavelength less turns its wave by one full turn.
            double turn = 2.0 * DSE_PI * y * sin_angle / wavelength;
            this_slit = dse_complex_add(this_slit, dse_complex_from_polar(1.0, turn));
        }
        all = dse_complex_add(all, this_slit);
        one_by_one += dse_complex_length_squared(this_slit);
    }
    // with the detector on we know the slit, so waves from different slits cannot cancel.
    double total = s->detector_on ? one_by_one : dse_complex_length_squared(all);
    // divide by the brightest possible total, when every wave is in step.
    double waves = (double)s->slit_count * POINTS_PER_SLIT;
    return total / (waves * waves);
}
