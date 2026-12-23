#include "particles.h"
#include "screen.h"

#include <math.h>
#include <unity.h>

#define POINTS 501
#define HITS 100000

// the brightness curve of the screen, and how many particles landed on each point.
static dse_settings s;
static dse_vector screen;
static int counts[POINTS];

void setUp(void) {
    s = dse_settings_default();
    dse_vector_create(&screen, POINTS);
}

void tearDown(void) {
    dse_vector_destroy(&screen);
}

// sends one particle after another, like in the real experiment, and counts where they land.
static void send_particles(uint64_t seed) {
    dse_random r = dse_random_start(seed);
    for (int i = 0; i < POINTS; i++) {
        counts[i] = 0;
    }
    for (int i = 0; i < HITS; i++) {
        counts[dse_particle_land(&screen, &r)]++;
    }
}

// the share of particles on every point must match the share of light on that point.
// the brightest point gets about 1.7 % of the light. after 100000 particles its share
// is usually within 0.0004 of that, so 0.002 (five times more) is a safe limit.
static void check_hits_match_the_curve(void) {
    double total = 0.0;
    for (int i = 0; i < POINTS; i++) {
        total += dse_vector_get(&screen, i);
    }
    for (int i = 0; i < POINTS; i++) {
        double light_share = dse_vector_get(&screen, i) / total;
        double hit_share = (double)counts[i] / HITS;
        TEST_ASSERT_DOUBLE_WITHIN(0.002, light_share, hit_share);
    }
}

static void test_particles_build_up_the_fringes(void) {
    dse_screen_fill(&s, &screen);
    send_particles(1);
    check_hits_match_the_curve();
}

// with the detector the particles still build up a pattern, but without fringes.
static void test_particles_with_detector_build_up_no_fringes(void) {
    s.detector_on = true;
    dse_screen_fill(&s, &screen);
    send_particles(2);
    check_hits_match_the_curve();
}

static void test_electrons_build_up_the_fringes_too(void) {
    s.source = DSE_ELECTRONS;
    s.slit_width = 0.5e-6;
    s.slit_distance = 2e-6;
    dse_screen_fill(&s, &screen);
    send_particles(3);
    check_hits_match_the_curve();
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_particles_build_up_the_fringes);
    RUN_TEST(test_particles_with_detector_build_up_no_fringes);
    RUN_TEST(test_electrons_build_up_the_fringes_too);
    return UNITY_END();
}
