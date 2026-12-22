#include "physics.h"

#include <math.h>

bool dse_electron_wavelength(double voltage, double *wavelength) {
    if (!isfinite(voltage) || voltage <= 0.0) {
        return false; // nan, infinity, zero or negative
    }
    // the voltage gives the electron its energy: charge * voltage = momentum^2 / (2 * mass).
    // this ignores relativity: at 50,000 volts the real wavelength is about 2 % shorter.
    double momentum = sqrt(2.0 * DSE_ELECTRON_MASS * DSE_ELECTRON_CHARGE * voltage);
    // de broglie: every particle is also a wave, with wavelength = h / momentum.
    *wavelength = DSE_PLANCK / momentum;
    return true;
}
