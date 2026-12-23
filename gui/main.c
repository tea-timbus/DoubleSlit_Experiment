#include "screen.h"
#include "settings.h"

#include <raylib.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 700

// where the screen of the experiment is drawn in the window, in pixels.
#define BAND_LEFT 350
#define BAND_WIDTH 800
#define BAND_TOP 420
#define BAND_HEIGHT 200
#define CURVE_HEIGHT 250 // how tall the brightness curve above the band is

// draws the screen as a band, bright where the pattern is bright, with the curve above it.
// the band has one column of pixels for every point of the screen.
static void draw_pattern(const dse_vector *screen) {
    for (int i = 0; i < screen->size; i++) {
        double brightness = dse_vector_get(screen, i);
        unsigned char grey = (unsigned char)(255.0 * brightness);
        Color colour = {grey, grey, grey, 255};
        DrawRectangle(BAND_LEFT + i, BAND_TOP, 1, BAND_HEIGHT, colour);
        if (i > 0) {
            double before = dse_vector_get(screen, i - 1);
            Vector2 from = {BAND_LEFT + i - 1, BAND_TOP - 20 - CURVE_HEIGHT * before};
            Vector2 to = {BAND_LEFT + i, BAND_TOP - 20 - CURVE_HEIGHT * brightness};
            DrawLineV(from, to, YELLOW);
        }
    }
}

// shows how wide the screen is: its two edges, in millimetres from the middle.
static void draw_scale(const dse_settings *settings) {
    double half_width_mm = dse_screen_half_width(settings) * 1000.0;
    int below = BAND_TOP + BAND_HEIGHT + 10;
    DrawText(TextFormat("-%.3f mm", half_width_mm), BAND_LEFT, below, 20, LIGHTGRAY);
    DrawText("0", BAND_LEFT + BAND_WIDTH / 2, below, 20, LIGHTGRAY);
    const char *right = TextFormat("+%.3f mm", half_width_mm);
    DrawText(right, BAND_LEFT + BAND_WIDTH - MeasureText(right, 20), below, 20, LIGHTGRAY);
}

int main(void) {
    dse_settings settings = dse_settings_default();
    dse_vector screen;
    if (!dse_vector_create(&screen, BAND_WIDTH)) {
        return 1; // not enough memory to even start
    }
    bool filled = dse_screen_fill(&settings, &screen);

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Double-Slit Experiment");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Double-Slit Experiment", 20, 20, 30, RAYWHITE);
        if (filled) {
            draw_pattern(&screen);
            draw_scale(&settings);
        } else {
            DrawText(dse_status_message(dse_settings_check(&settings)), BAND_LEFT, BAND_TOP, 20, RED);
        }
        EndDrawing();
    }
    CloseWindow();
    dse_vector_destroy(&screen);
    return 0;
}
