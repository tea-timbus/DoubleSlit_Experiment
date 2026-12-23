#ifndef DSE_GUI_PANEL_H
#define DSE_GUI_PANEL_H

#include "settings.h"

#include <stdbool.h>

// where the panel is in the window, in pixels.
#define DSE_PANEL_LEFT 20
#define DSE_PANEL_WIDTH 300

// sets the text size and colours of the controls. call it once, after the window is open.
void dse_panel_setup(void);

// draws a control for every setting and lets the user change them.
// returns true if the user changed something in this frame.
bool dse_panel_draw(dse_settings *s);

#endif
