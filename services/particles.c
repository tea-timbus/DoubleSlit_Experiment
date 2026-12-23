#include "particles.h"

#include <math.h>

int dse_particle_land(const dse_vector *screen, dse_random *r) {
    double total = 0.0;
    for (int i = 0; i < screen->size; i++) {
        double brightness = dse_vector_get(screen, i);
        if (!(brightness >= 0.0) || isinf(brightness)) {
            return -1; // negative, nan or infinite
        }
        total += brightness;
    }
    if (total == 0.0) {
        return -1; // no light, so no particle can land
    }
    // put all the points in a row, each one as long as its brightness,
    // and pick a random place along the row. bright points are long, so they are picked more.
    double place = dse_random_next(r) * total;
    double sum = 0.0;
    for (int i = 0; i < screen->size - 1; i++) {
        sum += dse_vector_get(screen, i);
        if (place < sum) {
            return i;
        }
    }
    return screen->size - 1; // the place is past all the others, so it is on the last point
}
