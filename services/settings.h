#ifndef DSE_SERVICES_SETTINGS_H
#define DSE_SERVICES_SETTINGS_H

#include <stdbool.h>

// what goes through the slits.
typedef enum {
    DSE_LIGHT,
    DSE_ELECTRONS
} dse_source;

// everything the user can change, in metres and volts.
typedef struct {
    dse_source source;
    double wavelength;      // only used for light
    double voltage;         // only used for electrons
    double slit_width;
    double slit_distance;   // from the middle of one slit to the middle of the next
    int slit_count;
    double screen_distance; // from the slits to the screen
    bool detector_on;       // watches which slit each particle goes through
} dse_settings;

// the limits of every setting, limits included. the app will use them for its sliders too.
#define DSE_MIN_WAVELENGTH 380e-9 // violet
#define DSE_MAX_WAVELENGTH 750e-9 // red
#define DSE_MIN_VOLTAGE 10.0
#define DSE_MAX_VOLTAGE 50000.0   // above this, relativity makes our formula too wrong
#define DSE_MIN_SLIT_SIZE 0.1e-6  // for the width and for the distance
#define DSE_MAX_SLIT_WIDTH 1e-3
#define DSE_MAX_SLIT_DISTANCE 5e-3
#define DSE_MIN_SLIT_COUNT 1
#define DSE_MAX_SLIT_COUNT 5
#define DSE_MIN_SCREEN_DISTANCE 0.1
#define DSE_MAX_SCREEN_DISTANCE 10.0

// the result of a check: everything is ok, or which setting is wrong.
typedef enum {
    DSE_OK,
    DSE_BAD_SOURCE,
    DSE_BAD_WAVELENGTH,
    DSE_BAD_VOLTAGE,
    DSE_BAD_SLIT_COUNT,
    DSE_BAD_SLIT_WIDTH,
    DSE_BAD_SLIT_DISTANCE,
    DSE_SLITS_OVERLAP,
    DSE_BAD_SCREEN_DISTANCE
} dse_status;

// good starting settings: green light through two slits, one metre from the screen.
dse_settings dse_settings_default(void);

// checks every setting and returns the first problem it finds, or DSE_OK.
dse_status dse_settings_check(const dse_settings *s);

// a short message for the user that explains a status.
const char *dse_status_message(dse_status status);

#endif
