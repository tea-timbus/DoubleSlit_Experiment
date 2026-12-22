#ifndef DSE_SERVICES_PHYSICS_H
#define DSE_SERVICES_PHYSICS_H

#include <stdbool.h>

// planck's constant, in joule seconds.
#define DSE_PLANCK 6.62607015e-34

// the mass of an electron, in kilograms.
#define DSE_ELECTRON_MASS 9.1093837015e-31

// the charge of an electron, in coulombs, without the minus sign.
#define DSE_ELECTRON_CHARGE 1.602176634e-19

// the wavelength of an electron, in metres, after a voltage (in volts) has sped it up.
// returns false if the voltage is not a positive number.
bool dse_electron_wavelength(double voltage, double *wavelength);

#endif
