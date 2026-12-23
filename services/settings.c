#include "settings.h"

// true if the value is between the limits.
// nan fails every comparison and infinity is above every limit, so both are refused too.
static bool in_range(double value, double low, double high) {
    return value >= low && value <= high;
}

dse_settings dse_settings_default(void) {
    dse_settings s = {
            .source = DSE_LIGHT,
            .wavelength = 532e-9, // a green laser pointer
            .voltage = 50000.0,
            .slit_width = 0.05e-3,
            .slit_distance = 0.25e-3,
            .slit_count = 2,
            .screen_distance = 1.0,
            .detector_on = false,
    };
    return s;
}

dse_status dse_settings_check(const dse_settings *s) {
    if (s->source == DSE_LIGHT) {
        if (!in_range(s->wavelength, DSE_MIN_WAVELENGTH, DSE_MAX_WAVELENGTH)) {
            return DSE_BAD_WAVELENGTH;
        }
    } else if (s->source == DSE_ELECTRONS) {
        if (!in_range(s->voltage, DSE_MIN_VOLTAGE, DSE_MAX_VOLTAGE)) {
            return DSE_BAD_VOLTAGE;
        }
    } else {
        return DSE_BAD_SOURCE;
    }
    if (s->slit_count < DSE_MIN_SLIT_COUNT || s->slit_count > DSE_MAX_SLIT_COUNT) {
        return DSE_BAD_SLIT_COUNT;
    }
    if (!in_range(s->slit_width, DSE_MIN_SLIT_SIZE, DSE_MAX_SLIT_WIDTH)) {
        return DSE_BAD_SLIT_WIDTH;
    }
    if (!in_range(s->slit_distance, DSE_MIN_SLIT_SIZE, DSE_MAX_SLIT_DISTANCE)) {
        return DSE_BAD_SLIT_DISTANCE;
    }
    // with one slit there is nothing that could overlap.
    if (s->slit_count > 1 && s->slit_width >= s->slit_distance) {
        return DSE_SLITS_OVERLAP;
    }
    if (!in_range(s->screen_distance, DSE_MIN_SCREEN_DISTANCE, DSE_MAX_SCREEN_DISTANCE)) {
        return DSE_BAD_SCREEN_DISTANCE;
    }
    return DSE_OK;
}

const char *dse_status_message(dse_status status) {
    switch (status) {
        case DSE_OK:
            return "all settings are fine";
        case DSE_BAD_SOURCE:
            return "choose light or electrons";
        case DSE_BAD_WAVELENGTH:
            return "the wavelength must be between 380 and 750 nm";
        case DSE_BAD_VOLTAGE:
            return "the voltage must be between 10 and 50000 V";
        case DSE_BAD_SLIT_COUNT:
            return "the number of slits must be between 1 and 5";
        case DSE_BAD_SLIT_WIDTH:
            return "the slit width must be between 0.0001 and 1 mm";
        case DSE_BAD_SLIT_DISTANCE:
            return "the distance between the slits must be between 0.0001 and 5 mm";
        case DSE_SLITS_OVERLAP:
            return "the slits must be narrower than the distance between them";
        case DSE_BAD_SCREEN_DISTANCE:
            return "the screen must be between 0.1 and 10 m away";
    }
    return "unknown problem"; // a number that is not one of the statuses above
}
