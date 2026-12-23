#include "panel.h"
#include "screen.h"
#include "settings.h"
#include "units.h"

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

// shows how wide the screen is: its two edges, measured from the middle.
static void draw_scale(const dse_settings *settings) {
    char edge[32];
    dse_length_text(dse_screen_half_width(settings), edge, sizeof edge);
    int below = BAND_TOP + BAND_HEIGHT + 10;
    DrawText(TextFormat("-%s", edge), BAND_LEFT, below, 20, LIGHTGRAY);
    DrawText("0", BAND_LEFT + BAND_WIDTH / 2, below, 20, LIGHTGRAY);
    const char *right = TextFormat("+%s", edge);
    DrawText(right, BAND_LEFT + BAND_WIDTH - MeasureText(right, 20), below, 20, LIGHTGRAY);
}

int main(void) {
    dse_settings settings = dse_settings_default(); // the last good settings: the pattern shows these
    dse_settings wanted = settings;                  // what the controls show, which may be wrong
    dse_status status = DSE_OK;
    dse_vector screen;
    if (!dse_vector_create(&screen, BAND_WIDTH)) {
        return 1; // not enough memory to even start
    }
    dse_screen_fill(&settings, &screen);

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Double-Slit Experiment");
    SetTargetFPS(60);
    dse_panel_setup();
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Double-Slit Experiment", 20, 20, 30, RAYWHITE);
        if (dse_panel_draw(&wanted)) {
            status = dse_settings_check(&wanted);
            if (status == DSE_OK) {
                settings = wanted;
                dse_screen_fill(&settings, &screen); // cannot fail: the settings were just checked
            }
        }
        if (status != DSE_OK) {
            DrawText(dse_status_message(status), BAND_LEFT, 80, 20, RED);
            DrawText("the pattern shows the last good settings", BAND_LEFT, 105, 20, RED);
        }
        draw_pattern(&screen);
        draw_scale(&settings);
        EndDrawing();
    }
    CloseWindow();
    dse_vector_destroy(&screen);
    return 0;
}
