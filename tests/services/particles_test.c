#include "particles.h"

#include <math.h>
#include <unity.h>

#define HITS 10000

// a small screen of three points that every test can fill.
static dse_vector screen;
static dse_random r;

void setUp(void) {
    dse_vector_create(&screen, 3);
    r = dse_random_start(1);
}

void tearDown(void) {
    dse_vector_destroy(&screen);
}

static void light(double bottom, double middle, double top) {
    dse_vector_set(&screen, 0, bottom);
    dse_vector_set(&screen, 1, middle);
    dse_vector_set(&screen, 2, top);
}

// sends many particles and counts how many land on each of the three points.
static void count_hits(int counts[3]) {
    counts[0] = counts[1] = counts[2] = 0;
    for (int i = 0; i < HITS; i++) {
        counts[dse_particle_land(&screen, &r)]++;
    }
}

static void test_screen_without_light_is_refused(void) {
    light(0.0, 0.0, 0.0);
    TEST_ASSERT_EQUAL_INT(-1, dse_particle_land(&screen, &r));
}

static void test_bad_brightness_is_refused(void) {
    double garbage[] = {-0.5, NAN, INFINITY};
    for (int i = 0; i < 3; i++) {
        light(1.0, garbage[i], 1.0);
        TEST_ASSERT_EQUAL_INT(-1, dse_particle_land(&screen, &r));
    }
}

static void test_dark_points_are_never_hit(void) {
    int counts[3];
    light(1.0, 0.0, 1.0);
    count_hits(counts);
    TEST_ASSERT_EQUAL_INT(0, counts[1]);
    light(1.0, 1.0, 0.0); // the last point is a special case in the code
    count_hits(counts);
    TEST_ASSERT_EQUAL_INT(0, counts[2]);
}

static void test_only_lit_point_is_always_hit(void) {
    light(0.0, 0.0, 0.7);
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL_INT(2, dse_particle_land(&screen, &r));
    }
}

// three times brighter means three times more hits: 1 + 3 = 4, so a quarter and three quarters.
// with 10000 hits a count is usually within 45 of what we expect, so 200 is a safe limit.
static void test_hits_follow_the_brightness(void) {
    int counts[3];
    light(1.0, 0.0, 3.0);
    count_hits(counts);
    TEST_ASSERT_INT_WITHIN(200, HITS / 4, counts[0]);
    TEST_ASSERT_INT_WITHIN(200, 3 * HITS / 4, counts[2]);
}

static void test_same_seed_gives_same_hits(void) {
    light(0.2, 0.5, 0.3);
    dse_random a = dse_random_start(99);
    dse_random b = dse_random_start(99);
    for (int i = 0; i < 100; i++) {
        int from_a = dse_particle_land(&screen, &a);
        int from_b = dse_particle_land(&screen, &b);
        TEST_ASSERT_EQUAL_INT(from_a, from_b);
    }
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_screen_without_light_is_refused);
    RUN_TEST(test_bad_brightness_is_refused);
    RUN_TEST(test_dark_points_are_never_hit);
    RUN_TEST(test_only_lit_point_is_always_hit);
    RUN_TEST(test_hits_follow_the_brightness);
    RUN_TEST(test_same_seed_gives_same_hits);
    return UNITY_END();
}
