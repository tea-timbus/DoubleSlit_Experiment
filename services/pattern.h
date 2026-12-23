#ifndef DSE_SERVICES_PATTERN_H
#define DSE_SERVICES_PATTERN_H

#include "settings.h"

// the wavelength that goes through the slits, in metres:
// the light's own, or the electron's, worked out from the voltage.
// returns nan if the settings do not pass dse_settings_check.
double dse_wavelength(const dse_settings *s);

// how bright the screen is at a height (in metres) above or below its middle:
// 1 where every wave arrives in step, 0 where they all cancel out.
// returns nan if the settings do not pass dse_settings_check or the height is not a number.
double dse_brightness(const dse_settings *s, double height);

#endif
