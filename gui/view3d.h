#ifndef DSE_GUI_VIEW3D_H
#define DSE_GUI_VIEW3D_H

#include "tank.h"

#include <raylib.h>

// where the 3d picture is drawn in the window, in pixels.
#define DSE_VIEW3D_LEFT 350
#define DSE_VIEW3D_TOP 70
#define DSE_VIEW3D_WIDTH 800
#define DSE_VIEW3D_HEIGHT 610

// the camera that looks at the tank, and the picture it draws into.
typedef struct {
    float angle;            // how far the camera has gone around the tank, in radians
    float distance;         // how far the camera is from the middle of the tank
    RenderTexture2D picture; // the 3d picture, drawn first and then put in the window
} dse_view3d;

// gets the camera and the picture ready. call it once, after the window is open.
void dse_view3d_start(dse_view3d *v);

// gives the picture back. call it once, before the window is closed.
void dse_view3d_stop(dse_view3d *v);

// turns the camera when the mouse is dragged over the picture, and moves it closer or
// further with the mouse wheel. then draws the water and the wall in 3d.
void dse_view3d_draw(dse_view3d *v, const dse_tank *t);

#endif
