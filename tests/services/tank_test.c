#include "tank.h"

#include <math.h>
#include <unity.h>

#define MIDDLE (DSE_TANK_SIZE / 2)
#define BEHIND (DSE_TANK_WALL_ROW + 5) // a row a little behind the wall

// a tank with the default settings that every test can use, or remake.
static dse_settings settings;
static dse_tank tank;

void setUp(void) {
    settings = dse_settings_default();
    dse_tank_create(&tank, &settings);
}

void tearDown(void) {
    dse_tank_destroy(&tank);
}

static void remake(void) {
    dse_tank_destroy(&tank);
    TEST_ASSERT_TRUE(dse_tank_create(&tank, &settings));
}

static void step_many(int count) {
    for (int i = 0; i < count; i++) {
        dse_tank_step(&tank);
    }
}

// counts the openings in the wall: places where a wall point is followed by an open one.
static int count_openings(void) {
    int openings = 0;
    for (int column = 1; column < DSE_TANK_SIZE; column++) {
        bool wall_before = dse_tank_is_wall(&tank, DSE_TANK_WALL_ROW, column - 1);
        bool open_here = !dse_tank_is_wall(&tank, DSE_TANK_WALL_ROW, column);
        if (wall_before && open_here) {
            openings++;
        }
    }
    return openings;
}

static int count_open_points(void) {
    int open = 0;
    for (int column = 0; column < DSE_TANK_SIZE; column++) {
        if (!dse_tank_is_wall(&tank, DSE_TANK_WALL_ROW, column)) {
            open++;
        }
    }
    return open;
}

// the largest height in one row, up or down.
static double biggest_wave(int row) {
    double biggest = 0.0;
    for (int column = 0; column < DSE_TANK_SIZE; column++) {
        biggest = fmax(biggest, fabs(dse_tank_height(&tank, row, column)));
    }
    return biggest;
}

static void test_bad_settings_are_refused(void) {
    dse_tank bad;
    settings.slit_count = 0;
    TEST_ASSERT_FALSE(dse_tank_create(&bad, &settings));
    dse_tank_destroy(&bad); // must be safe after a failed create
    settings = dse_settings_default();
    settings.wavelength = NAN;
    TEST_ASSERT_FALSE(dse_tank_create(&bad, &settings));
    dse_tank_destroy(&bad);
}

static void test_new_tank_is_calm(void) {
    TEST_ASSERT_EQUAL_INT(0, tank.time);
    for (int row = 0; row < DSE_TANK_SIZE; row++) {
        TEST_ASSERT_EQUAL_DOUBLE(0.0, biggest_wave(row));
    }
}

static void test_wall_has_one_opening_per_slit(void) {
    for (int count = DSE_MIN_SLIT_COUNT; count <= DSE_MAX_SLIT_COUNT; count++) {
        settings.slit_count = count;
        remake();
        TEST_ASSERT_EQUAL_INT(count, count_openings());
    }
}

// two slits sit half a distance (10 points) left and right of the middle.
// the default width is 0.2 of the distance, so 4 points: the points closer than 2 to a middle.
static void test_slits_are_in_the_right_place(void) {
    TEST_ASSERT_TRUE(dse_tank_is_wall(&tank, DSE_TANK_WALL_ROW, MIDDLE));
    TEST_ASSERT_FALSE(dse_tank_is_wall(&tank, DSE_TANK_WALL_ROW, MIDDLE - 10));
    TEST_ASSERT_FALSE(dse_tank_is_wall(&tank, DSE_TANK_WALL_ROW, MIDDLE + 10));
    TEST_ASSERT_EQUAL_INT(6, count_open_points()); // 3 points in each slit
}

static void test_wider_slits_have_more_open_points(void) {
    int narrow = count_open_points();
    settings.slit_width = 0.2e-3;
    remake();
    TEST_ASSERT_TRUE(count_open_points() > narrow);
}

// with one slit the width may be bigger than the distance, but the opening stays small.
// a very thin slit still keeps one open point.
static void test_slit_width_is_kept_in_limits(void) {
    settings.slit_count = 1;
    settings.slit_width = 1e-3;
    settings.slit_distance = 0.1e-6;
    remake();
    TEST_ASSERT_EQUAL_INT(19, count_open_points()); // closer than 10 to the middle
    settings.slit_width = 0.1e-6;
    settings.slit_distance = 5e-3;
    remake();
    TEST_ASSERT_EQUAL_INT(1, count_open_points());
}

static void test_wavelength_follows_the_light(void) {
    TEST_ASSERT_EQUAL_DOUBLE(DSE_TANK_WAVELENGTH, tank.wavelength);
    settings.wavelength = 665e-9; // 1.25 times the default 532 nm
    remake();
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 1.25 * DSE_TANK_WAVELENGTH, tank.wavelength);
    settings.source = DSE_ELECTRONS;
    remake();
    TEST_ASSERT_EQUAL_DOUBLE(DSE_TANK_WAVELENGTH, tank.wavelength);
}

// a point only feels its neighbours, so a wave moves at most one row per step.
// the row behind the wall is 40 rows from the wave maker, so it stays calm for 40 steps.
static void test_waves_need_time_to_reach_the_wall(void) {
    step_many(39);
    TEST_ASSERT_EQUAL_INT(39, tank.time);
    TEST_ASSERT_TRUE(biggest_wave(DSE_TANK_SOURCE_ROW + 1) > 0.0);
    TEST_ASSERT_EQUAL_DOUBLE(0.0, biggest_wave(BEHIND));
    step_many(200);
    TEST_ASSERT_TRUE(biggest_wave(BEHIND) > 0.1);
}

// the wave maker goes from -1 to 1. with 665 nm the waves used to bounce between the wall
// and the wave maker and grow more than 20 times higher. now they must stay small.
static void test_waves_never_build_up(void) {
    settings.wavelength = 665e-9;
    remake();
    step_many(1000);
    for (int row = 0; row < DSE_TANK_SIZE; row++) {
        TEST_ASSERT_TRUE(biggest_wave(row) < 2.0);
    }
}

static void test_walls_never_move(void) {
    step_many(200);
    TEST_ASSERT_EQUAL_DOUBLE(0.0, dse_tank_height(&tank, DSE_TANK_WALL_ROW, MIDDLE));
}

// the slits are the same on both sides of the middle, so the waves are too.
static void test_waves_are_the_same_on_both_sides(void) {
    settings.slit_count = 3;
    remake();
    step_many(200);
    for (int column = 0; column < MIDDLE; column++) {
        double left = dse_tank_height(&tank, BEHIND + 20, column);
        double right = dse_tank_height(&tank, BEHIND + 20, DSE_TANK_SIZE - 1 - column);
        TEST_ASSERT_DOUBLE_WITHIN(1e-9, left, right);
    }
}

static void test_outside_the_tank(void) {
    TEST_ASSERT_TRUE(isnan(dse_tank_height(&tank, -1, 0)));
    TEST_ASSERT_FALSE(dse_tank_is_wall(&tank, 0, DSE_TANK_SIZE));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_bad_settings_are_refused);
    RUN_TEST(test_new_tank_is_calm);
    RUN_TEST(test_wall_has_one_opening_per_slit);
    RUN_TEST(test_slits_are_in_the_right_place);
    RUN_TEST(test_wider_slits_have_more_open_points);
    RUN_TEST(test_slit_width_is_kept_in_limits);
    RUN_TEST(test_wavelength_follows_the_light);
    RUN_TEST(test_waves_need_time_to_reach_the_wall);
    RUN_TEST(test_waves_never_build_up);
    RUN_TEST(test_walls_never_move);
    RUN_TEST(test_waves_are_the_same_on_both_sides);
    RUN_TEST(test_outside_the_tank);
    return UNITY_END();
}
