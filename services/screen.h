#ifndef DSE_SERVICES_SCREEN_H
#define DSE_SERVICES_SCREEN_H

#include "settings.h"
#include "vector.h"

// the screen shows at most this many fringes on each side of the middle,
// so they are never too thin to draw.
#define DSE_MAX_FRINGES 10

// how far the screen reaches above and below its middle, in metres.
// it shows the bright middle and the next two dark bands of one slit,
// but at most DSE_MAX_FRINGES fringes on each side and at most 30 degrees.
// returns nan if the settings do not pass dse_settings_check.
double dse_screen_half_width(const dse_settings *s);

// fills the vector with the brightness at evenly spaced heights,
// from the bottom of the screen (position 0) to the top (the last position).
// returns false if the settings do not pass dse_settings_check
// or the vector has fewer than 2 values.
bool dse_screen_fill(const dse_settings *s, dse_vector *screen);

#endif
