#include "wave_solver.h"

#include <math.h>
#include <unity.h>

#define TOLERANCE 1e-12
#define SIZE 21
#define MIDDLE 10

// a calm surface that every test can use.
static dse_wave w;

void setUp(void) {
    dse_wave_create(&w, SIZE, SIZE);
}

void tearDown(void) {
    dse_wave_destroy(&w);
}

static void step_many(int count) {
    for (int i = 0; i < count; i++) {
        dse_wave_step(&w);
    }
}

static void check(double expected, int row, int column) {
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, expected, dse_wave_get_height(&w, row, column));
}

static void test_bad_size_is_refused(void) {
    dse_wave bad;
    TEST_ASSERT_FALSE(dse_wave_create(&bad, 0, 5));
    TEST_ASSERT_FALSE(dse_wave_create(&bad, 5, -1));
}

static void test_calm_water_stays_calm(void) {
    step_many(50);
    for (int row = 0; row < SIZE; row++) {
        for (int column = 0; column < SIZE; column++) {
            check(0.0, row, column);
        }
    }
}

static void test_edge_and_outside_cannot_be_moved(void) {
    TEST_ASSERT_FALSE(dse_wave_set_height(&w, 0, MIDDLE, 1.0));
    TEST_ASSERT_FALSE(dse_wave_set_height(&w, SIZE - 1, MIDDLE, 1.0));
    TEST_ASSERT_FALSE(dse_wave_set_height(&w, MIDDLE, 0, 1.0));
    TEST_ASSERT_FALSE(dse_wave_set_height(&w, MIDDLE, SIZE - 1, 1.0));
    TEST_ASSERT_FALSE(dse_wave_set_height(&w, -1, SIZE, 1.0));
    TEST_ASSERT_TRUE(isnan(dse_wave_get_height(&w, -1, 0)));
}

// worked out by hand: the peak drops to 0 and each neighbour rises to a quarter.
static void test_first_step_of_a_single_peak(void) {
    TEST_ASSERT_TRUE(dse_wave_set_height(&w, MIDDLE, MIDDLE, 1.0));
    dse_wave_step(&w);
    check(0.0, MIDDLE, MIDDLE);
    check(0.25, MIDDLE - 1, MIDDLE);
    check(0.25, MIDDLE + 1, MIDDLE);
    check(0.25, MIDDLE, MIDDLE - 1);
    check(0.25, MIDDLE, MIDDLE + 1);
    check(0.0, MIDDLE + 1, MIDDLE + 1);
}

static void test_ripple_is_the_same_in_all_directions(void) {
    dse_wave_set_height(&w, MIDDLE, MIDDLE, 1.0);
    step_many(12);
    for (int i = 1; i < MIDDLE; i++) {
        double right = dse_wave_get_height(&w, MIDDLE, MIDDLE + i);
        check(right, MIDDLE, MIDDLE - i);
        check(right, MIDDLE - i, MIDDLE);
        check(right, MIDDLE + i, MIDDLE);
    }
}

static void test_ripple_needs_time_to_arrive(void) {
    dse_wave_set_height(&w, MIDDLE, MIDDLE, 1.0);
    step_many(4);
    check(0.0, MIDDLE, MIDDLE + 5);
    dse_wave_step(&w);
    TEST_ASSERT_TRUE(dse_wave_get_height(&w, MIDDLE, MIDDLE + 5) > 0.0);
}

static void test_heights_never_explode(void) {
    dse_wave_set_height(&w, MIDDLE, MIDDLE, 1.0);
    for (int i = 0; i < 2000; i++) {
        dse_wave_step(&w);
        TEST_ASSERT_TRUE(fabs(dse_wave_get_height(&w, MIDDLE, MIDDLE)) < 2.0);
    }
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_bad_size_is_refused);
    RUN_TEST(test_calm_water_stays_calm);
    RUN_TEST(test_edge_and_outside_cannot_be_moved);
    RUN_TEST(test_first_step_of_a_single_peak);
    RUN_TEST(test_ripple_is_the_same_in_all_directions);
    RUN_TEST(test_ripple_needs_time_to_arrive);
    RUN_TEST(test_heights_never_explode);
    return UNITY_END();
}
