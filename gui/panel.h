#ifndef DSE_GUI_PANEL_H
#define DSE_GUI_PANEL_H

#include "settings.h"

#include <stdbool.h>

// where the panel is in the window, in pixels.
#define DSE_PANEL_LEFT 20
#define DSE_PANEL_WIDTH 300

// the slowest and fastest speed of the particles, in particles per frame.
#define DSE_MIN_SPEED 1.0
#define DSE_MAX_SPEED 1000.0

// what the user chose for the particles.
typedef struct {
    bool paused;  // true while no new particles are sent
    double speed; // how many particles are sent in every frame
} dse_run;

// sets the text size and colours of the controls. call it once, after the window is open.
void dse_panel_setup(void);

// draws a control for every setting and lets the user change them.
// returns true if the user changed something in this frame.
bool dse_panel_draw(dse_settings *s);

// draws the pause and restart buttons and the speed slider, below the settings.
// returns true if the user pressed restart in this frame.
bool dse_panel_run(dse_run *run);

// draws the switch between the screen and the 3d tank, at the top right of the window.
// tank_view is true while the tank is shown.
void dse_panel_view(bool *tank_view);

#endif
