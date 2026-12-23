#include "panel.h"

#include "physics.h"
#include "units.h"

#include <math.h>
#include <raylib.h>

// raygui is a single header: this line puts its code here, in this file only.
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#define LINE 24 // the height of one line of text or one control, in pixels

static double clamp(double value, double low, double high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

// a label with the name and value of a setting, and a slider below it.
// on a powers-of-ten slider, every step multiplies the value by the same amount,
// so 0.1 um gets as much room as 1 mm. returns true if the user moved the slider.
static bool slider(float y, const char *label, double *value, double low, double high, bool powers_of_ten) {
    GuiLabel((Rectangle){DSE_PANEL_LEFT, y, DSE_PANEL_WIDTH, LINE}, label);
    float position = (float)(powers_of_ten ? log10(*value) : *value);
    float start = (float)(powers_of_ten ? log10(low) : low);
    float end = (float)(powers_of_ten ? log10(high) : high);
    float before = position;
    GuiSliderBar((Rectangle){DSE_PANEL_LEFT, y + LINE, DSE_PANEL_WIDTH, 20}, NULL, NULL, &position, start, end);
    if (position == before) {
        return false;
    }
    double moved = powers_of_ten ? pow(10.0, position) : position;
    // rounding could put the value just past a limit, so it is kept inside them.
    *value = clamp(moved, low, high);
    return true;
}

void dse_panel_setup(void) {
    GuiSetStyle(DEFAULT, TEXT_SIZE, 18);
    GuiSetStyle(LABEL, TEXT_COLOR_NORMAL, ColorToInt(RAYWHITE));
}

bool dse_panel_draw(dse_settings *s) {
    bool changed = false;
    char text[32];
    float y = 80;

    int source = s->source == DSE_ELECTRONS ? 1 : 0;
    GuiToggleGroup((Rectangle){DSE_PANEL_LEFT, y, DSE_PANEL_WIDTH / 2, 30}, "Light;Electrons", &source);
    dse_source chosen = source == 1 ? DSE_ELECTRONS : DSE_LIGHT;
    if (chosen != s->source) {
        s->source = chosen;
        changed = true;
    }
    y += 50;

    if (s->source == DSE_LIGHT) {
        dse_length_text(s->wavelength, text, sizeof text);
        if (slider(y, TextFormat("Wavelength: %s", text), &s->wavelength,
                   DSE_MIN_WAVELENGTH, DSE_MAX_WAVELENGTH, false)) {
            changed = true;
        }
    } else {
        if (slider(y, TextFormat("Voltage: %.0f V", s->voltage), &s->voltage,
                   DSE_MIN_VOLTAGE, DSE_MAX_VOLTAGE, true)) {
            changed = true;
        }
        // electrons have no colour to choose: their wavelength follows from the voltage.
        double wavelength = NAN;
        dse_electron_wavelength(s->voltage, &wavelength);
        dse_length_text(wavelength, text, sizeof text);
        GuiLabel((Rectangle){DSE_PANEL_LEFT, y + 2 * LINE, DSE_PANEL_WIDTH, LINE},
                 TextFormat("Wavelength: %s", text));
    }
    y += 84;

    dse_length_text(s->slit_width, text, sizeof text);
    if (slider(y, TextFormat("Slit width: %s", text), &s->slit_width,
               DSE_MIN_SLIT_SIZE, DSE_MAX_SLIT_WIDTH, true)) {
        changed = true;
    }
    y += 62;

    dse_length_text(s->slit_distance, text, sizeof text);
    if (slider(y, TextFormat("Distance between slits: %s", text), &s->slit_distance,
               DSE_MIN_SLIT_SIZE, DSE_MAX_SLIT_DISTANCE, true)) {
        changed = true;
    }
    y += 62;

    dse_length_text(s->screen_distance, text, sizeof text);
    if (slider(y, TextFormat("Distance to the screen: %s", text), &s->screen_distance,
               DSE_MIN_SCREEN_DISTANCE, DSE_MAX_SCREEN_DISTANCE, false)) {
        changed = true;
    }
    y += 62;

    GuiLabel((Rectangle){DSE_PANEL_LEFT, y, DSE_PANEL_WIDTH, LINE}, "Number of slits");
    int count = s->slit_count;
    GuiSpinner((Rectangle){DSE_PANEL_LEFT, y + LINE, 130, 30}, NULL, &count,
               DSE_MIN_SLIT_COUNT, DSE_MAX_SLIT_COUNT, false);
    if (count != s->slit_count) {
        s->slit_count = count;
        changed = true;
    }
    y += 70;

    bool detector = s->detector_on;
    GuiCheckBox((Rectangle){DSE_PANEL_LEFT, y, LINE, LINE}, "Detector at the slits", &detector);
    if (detector != s->detector_on) {
        s->detector_on = detector;
        changed = true;
    }
    y += 45;

    if (GuiButton((Rectangle){DSE_PANEL_LEFT, y, DSE_PANEL_WIDTH / 2, 30}, "Reset")) {
        *s = dse_settings_default();
        changed = true;
    }
    return changed;
}

bool dse_panel_run(dse_run *run) {
    float y = 570;
    if (GuiButton((Rectangle){DSE_PANEL_LEFT, y, DSE_PANEL_WIDTH / 2 - 5, 30},
                  run->paused ? "Resume" : "Pause")) {
        run->paused = !run->paused;
    }
    bool restart = GuiButton((Rectangle){DSE_PANEL_LEFT + DSE_PANEL_WIDTH / 2 + 5, y,
                                         DSE_PANEL_WIDTH / 2 - 5, 30}, "Restart");
    y += 45;
    slider(y, TextFormat("Speed: %.0f particles per frame", run->speed), &run->speed,
           DSE_MIN_SPEED, DSE_MAX_SPEED, true);
    return restart;
}

void dse_panel_view(bool *tank_view) {
    int chosen = *tank_view ? 1 : 0;
    GuiToggleGroup((Rectangle){910, 20, 120, 30}, "Screen;Tank 3D", &chosen);
    *tank_view = chosen == 1;
}
