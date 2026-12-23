#include "settings.h"

#include <math.h>
#include <string.h>
#include <unity.h>

// every test starts from the good default settings and breaks one thing.
static dse_settings s;

void setUp(void) {
    s = dse_settings_default();
}

void tearDown(void) {}

static void check(dse_status expected) {
    TEST_ASSERT_EQUAL_INT(expected, dse_settings_check(&s));
}

static void test_default_settings_are_fine(void) {
    check(DSE_OK);
    s.source = DSE_ELECTRONS;
    check(DSE_OK);
}

static void test_unknown_source_is_refused(void) {
    s.source = (dse_source)7;
    check(DSE_BAD_SOURCE);
}

static void test_wavelength_limits(void) {
    s.wavelength = DSE_MIN_WAVELENGTH;
    check(DSE_OK);
    s.wavelength = DSE_MAX_WAVELENGTH;
    check(DSE_OK);
    s.wavelength = 379e-9;
    check(DSE_BAD_WAVELENGTH);
    s.wavelength = 751e-9;
    check(DSE_BAD_WAVELENGTH);
}

static void test_wavelength_garbage(void) {
    double garbage[] = {0.0, -532e-9, NAN, INFINITY, -INFINITY};
    for (int i = 0; i < 5; i++) {
        s.wavelength = garbage[i];
        check(DSE_BAD_WAVELENGTH);
    }
}

static void test_voltage_limits_and_garbage(void) {
    s.source = DSE_ELECTRONS;
    s.voltage = DSE_MIN_VOLTAGE;
    check(DSE_OK);
    s.voltage = DSE_MAX_VOLTAGE;
    check(DSE_OK);
    double garbage[] = {9.9, 50001.0, 0.0, -100.0, NAN, INFINITY};
    for (int i = 0; i < 6; i++) {
        s.voltage = garbage[i];
        check(DSE_BAD_VOLTAGE);
    }
}

// light does not care about the voltage, and electrons do not care about the wavelength.
static void test_only_the_used_value_is_checked(void) {
    s.voltage = NAN;
    check(DSE_OK);
    s.source = DSE_ELECTRONS;
    s.voltage = 1000.0;
    s.wavelength = NAN;
    check(DSE_OK);
}

static void test_slit_count_limits(void) {
    s.slit_count = 1;
    check(DSE_OK);
    s.slit_count = 5;
    check(DSE_OK);
    int garbage[] = {0, 6, -3, 1000};
    for (int i = 0; i < 4; i++) {
        s.slit_count = garbage[i];
        check(DSE_BAD_SLIT_COUNT);
    }
}

static void test_slit_width_limits_and_garbage(void) {
    s.slit_width = DSE_MIN_SLIT_SIZE;
    check(DSE_OK);
    s.slit_count = 1; // so the width may be bigger than the distance
    s.slit_width = DSE_MAX_SLIT_WIDTH;
    check(DSE_OK);
    double garbage[] = {0.09e-6, 1.1e-3, 0.0, -1e-3, NAN, INFINITY};
    for (int i = 0; i < 6; i++) {
        s.slit_width = garbage[i];
        check(DSE_BAD_SLIT_WIDTH);
    }
}

static void test_slit_distance_limits_and_garbage(void) {
    s.slit_distance = DSE_MAX_SLIT_DISTANCE;
    check(DSE_OK);
    s.slit_width = DSE_MIN_SLIT_SIZE;
    s.slit_distance = 0.2e-6;
    check(DSE_OK);
    double garbage[] = {0.09e-6, 5.1e-3, 0.0, -1e-3, NAN, INFINITY};
    for (int i = 0; i < 6; i++) {
        s.slit_distance = garbage[i];
        check(DSE_BAD_SLIT_DISTANCE);
    }
}

static void test_slits_cannot_overlap(void) {
    s.slit_width = s.slit_distance; // the slits touch, so there is no wall between them
    check(DSE_SLITS_OVERLAP);
    s.slit_width = 2.0 * s.slit_distance;
    check(DSE_SLITS_OVERLAP);
    s.slit_count = 1; // one slit cannot overlap with anything
    check(DSE_OK);
}

static void test_screen_distance_limits_and_garbage(void) {
    s.screen_distance = DSE_MIN_SCREEN_DISTANCE;
    check(DSE_OK);
    s.screen_distance = DSE_MAX_SCREEN_DISTANCE;
    check(DSE_OK);
    double garbage[] = {0.09, 10.1, 0.0, -1.0, NAN, INFINITY};
    for (int i = 0; i < 6; i++) {
        s.screen_distance = garbage[i];
        check(DSE_BAD_SCREEN_DISTANCE);
    }
}

// with two problems, the check reports the first one.
static void test_first_problem_is_reported(void) {
    s.wavelength = NAN;
    s.screen_distance = NAN;
    check(DSE_BAD_WAVELENGTH);
}

static void test_every_status_has_its_own_message(void) {
    for (int a = DSE_OK; a <= DSE_BAD_SCREEN_DISTANCE; a++) {
        for (int b = a + 1; b <= DSE_BAD_SCREEN_DISTANCE; b++) {
            TEST_ASSERT_TRUE(strcmp(dse_status_message(a), dse_status_message(b)) != 0);
        }
    }
    TEST_ASSERT_EQUAL_STRING("the slits must be narrower than the distance between them",
                             dse_status_message(DSE_SLITS_OVERLAP));
    TEST_ASSERT_EQUAL_STRING("unknown problem", dse_status_message((dse_status)99));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_default_settings_are_fine);
    RUN_TEST(test_unknown_source_is_refused);
    RUN_TEST(test_wavelength_limits);
    RUN_TEST(test_wavelength_garbage);
    RUN_TEST(test_voltage_limits_and_garbage);
    RUN_TEST(test_only_the_used_value_is_checked);
    RUN_TEST(test_slit_count_limits);
    RUN_TEST(test_slit_width_limits_and_garbage);
    RUN_TEST(test_slit_distance_limits_and_garbage);
    RUN_TEST(test_slits_cannot_overlap);
    RUN_TEST(test_screen_distance_limits_and_garbage);
    RUN_TEST(test_first_problem_is_reported);
    RUN_TEST(test_every_status_has_its_own_message);
    return UNITY_END();
}
