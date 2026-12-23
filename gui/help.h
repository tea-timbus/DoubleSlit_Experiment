#ifndef DSE_GUI_HELP_H
#define DSE_GUI_HELP_H

#include <stdbool.h>

// draws the help button at the top of the window. while the help is open, it also draws
// the help text over the picture. open is true while the help is shown.
// call it last in a frame, so the help is drawn on top of everything else.
void dse_help_draw(bool *open);

#endif
