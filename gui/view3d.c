#include "view3d.h"

#include <math.h>

#define HEIGHT_SCALE 4.0f  // how much taller the waves are drawn than they are
#define BEHIND_BOOST 3.0f  // waves behind the wall are smaller, so they are drawn this much taller
#define WALL_HEIGHT 6.0f
#define TILT 0.7f          // how far the camera looks down on the tank, in radians
#define CLOSEST 60.0f
#define FURTHEST 300.0f

// where a point of the tank is in the 3d world: the middle of the tank is at 0,
// and the height of the water goes up.
static Vector3 place(const dse_tank *t, int row, int column) {
    float height = (float)dse_tank_height(t, row, column) * HEIGHT_SCALE;
    if (row > DSE_TANK_WALL_ROW) {
        height *= BEHIND_BOOST;
    }
    float middle = DSE_TANK_SIZE / 2.0f;
    return (Vector3){column - middle, height, row - middle};
}

// crests are light blue and troughs dark blue.
static Color water_colour(float height) {
    float k = (height / HEIGHT_SCALE + 1.0f) / 2.0f; // 0 for a deep trough, 1 for a high crest
    k = fminf(fmaxf(k, 0.0f), 1.0f);
    return (Color){(unsigned char)(20 + 120 * k), (unsigned char)(60 + 170 * k),
                   (unsigned char)(140 + 115 * k), 255};
}

// every square between 4 points is drawn as 2 triangles. only every second point is used:
// drawing all of them would be 4 times slower, and it looks almost the same.
static void draw_water(const dse_tank *t) {
    for (int row = 0; row < DSE_TANK_SIZE - 1; row += 2) {
        for (int column = 0; column < DSE_TANK_SIZE - 1; column += 2) {
            Vector3 a = place(t, row, column);
            Vector3 b = place(t, row, column + 2);
            Vector3 c = place(t, row + 2, column);
            Vector3 d = place(t, row + 2, column + 2);
            Color colour = water_colour((a.y + b.y + c.y + d.y) / 4.0f);
            DrawTriangle3D(a, c, b, colour);
            DrawTriangle3D(b, c, d, colour);
        }
    }
}

static void draw_wall(const dse_tank *t) {
    for (int column = 0; column < DSE_TANK_SIZE; column++) {
        if (dse_tank_is_wall(t, DSE_TANK_WALL_ROW, column)) {
            Vector3 middle = place(t, DSE_TANK_WALL_ROW, column);
            middle.y = WALL_HEIGHT / 2.0f;
            DrawCube(middle, 1.0f, WALL_HEIGHT, 1.0f, GRAY);
        }
    }
}

static void move_camera(dse_view3d *v) {
    Rectangle area = {DSE_VIEW3D_LEFT, DSE_VIEW3D_TOP, DSE_VIEW3D_WIDTH, DSE_VIEW3D_HEIGHT};
    if (!CheckCollisionPointRec(GetMousePosition(), area)) {
        return; // the mouse is on the panel, not on the picture
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        v->angle -= GetMouseDelta().x * 0.01f;
    }
    v->distance -= GetMouseWheelMove() * 10.0f;
    v->distance = fminf(fmaxf(v->distance, CLOSEST), FURTHEST);
}

void dse_view3d_start(dse_view3d *v) {
    v->angle = 0.0f;
    v->distance = 170.0f;
    v->picture = LoadRenderTexture(DSE_VIEW3D_WIDTH, DSE_VIEW3D_HEIGHT);
}

void dse_view3d_stop(dse_view3d *v) {
    UnloadRenderTexture(v->picture);
}

void dse_view3d_draw(dse_view3d *v, const dse_tank *t) {
    move_camera(v);
    Camera3D camera = {0};
    camera.target = (Vector3){0.0f, 0.0f, 0.0f};
    // the camera goes around on a circle above the tank, always looking at its middle.
    // at angle 0 it stands behind the wave maker, so the waves move away from it.
    float across = v->distance * cosf(TILT);
    camera.position = (Vector3){across * sinf(v->angle), v->distance * sinf(TILT), -across * cosf(v->angle)};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    BeginTextureMode(v->picture);
    ClearBackground(BLACK);
    BeginMode3D(camera);
    draw_water(t);
    draw_wall(t);
    EndMode3D();
    EndTextureMode();
    // a picture drawn by the graphics card is upside down, so it is turned over with a negative height.
    Rectangle whole = {0.0f, 0.0f, DSE_VIEW3D_WIDTH, -DSE_VIEW3D_HEIGHT};
    DrawTextureRec(v->picture.texture, whole, (Vector2){DSE_VIEW3D_LEFT, DSE_VIEW3D_TOP}, WHITE);
}
