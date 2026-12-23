#include "help.h"

#include <raygui.h>
#include <raylib.h>

// where the help is drawn: over the picture, right of the panel.
#define LEFT 350
#define TOP 70
#define WIDTH 800
#define HEIGHT 610
#define LINE_HEIGHT 21
#define TEXT_SIZE 18

// the help text, one line at a time. a line that starts with # is a heading.
// the font has no greek letters, so micrometres are written um.
static const char *lines[] = {
        "# What you see",
        "Light or electrons go through slits in a wall and land on a screen behind it.",
        "Each one lands in a single spot, like a particle. But where they land follows",
        "a wave that went through all the slits at once. This is wave-particle duality.",
        "# Settings (left)",
        "Light / Electrons: what goes through the slits.",
        "Wavelength: how long the light wave is, 380 nm to 750 nm. Longer: wider stripes.",
        "Voltage: speeds up the electrons, 10 V to 50000 V. Faster means a shorter wave.",
        "Slit width: 0.1 um to 1 mm. Distance between slits: 0.1 um to 5 mm.",
        "Distance to the screen: 0.1 m to 10 m. Number of slits: 1 to 5.",
        "Detector at the slits: finds out the slit each one used. The fine stripes vanish.",
        "Reset: back to the starting settings.",
        "Pause and Restart work in both views. Speed: how many particles per frame.",
        "# Screen view",
        "Yellow curve: how bright the wave is. White dots: the particles that landed.",
        "A few dots look random. With thousands, the stripes of the wave appear.",
        "# Tank 3D view",
        "Water waves go through the slits and cross behind the wall.",
        "It is a model, not real size: the slits are much closer than in real life.",
        "Only the slits and the wavelength of light change it. The detector does not.",
        "Drag with the mouse to turn it, and scroll to zoom.",
        "# Red messages",
        "A setting that makes no sense, like slits that overlap, is refused.",
        "The picture keeps the last good settings until it is fixed.",
};

void dse_help_draw(bool *open) {
    if (GuiButton((Rectangle){790, 20, 110, 30}, *open ? "Close help" : "Help")) {
        *open = !*open;
    }
    if (!*open) {
        return;
    }
    DrawRectangle(LEFT, TOP, WIDTH, HEIGHT, (Color){20, 20, 30, 255});
    DrawRectangleLines(LEFT, TOP, WIDTH, HEIGHT, LIGHTGRAY);
    int count = (int)(sizeof lines / sizeof lines[0]);
    int y = TOP + 15;
    for (int i = 0; i < count; i++) {
        if (lines[i][0] == '#') {
            y += 8; // a little room above every heading
            DrawText(lines[i] + 2, LEFT + 20, y, TEXT_SIZE, YELLOW); // + 2 skips the "# "
        } else {
            DrawText(lines[i], LEFT + 20, y, TEXT_SIZE, RAYWHITE);
        }
        y += LINE_HEIGHT;
    }
}
