#include "screen.h"

#include "pattern.h"

#include <math.h>
#include <unity.h>

#define POINTS 501
#define MIDDLE 250

// every test starts from the default settings and an empty screen of 501 points.
static dse_settings s;
static dse_vector screen;

void setUp(void) {
    s = dse_settings_default();
    dse_vector_create(&screen, POINTS);
}

void tearDown(void) {
    dse_vector_destroy(&screen);
}

// all the light that reaches the screen: the brightness of every point added up.
static double total_light(void) {
    double total = 0.0;
    for (int i = 0; i < POINTS; i++) {
        total += dse_vector_get(&screen, i);
    }
    return total;
}

// counts the bright fringes: points brighter than both neighbours (and not almost dark).
static int bright_fringes(void) {
    int count = 0;
    for (int i = 1; i < POINTS - 1; i++) {
        double here = dse_vector_get(&screen, i);
        if (here > dse_vector_get(&screen, i - 1) && here >= dse_vector_get(&screen, i + 1) && here > 0.01) {
            count++;
        }
    }
    return count;
}

static void test_bad_input_is_refused(void) {
    s.slit_count = 0;
    TEST_ASSERT_TRUE(isnan(dse_screen_half_width(&s)));
    TEST_ASSERT_FALSE(dse_screen_fill(&s, &screen));
    TEST_ASSERT_EQUAL_DOUBLE(0.0, dse_vector_get(&screen, MIDDLE)); // left as it was

    s = dse_settings_default();
    dse_vector tiny;
    dse_vector_create(&tiny, 1);
    TEST_ASSERT_FALSE(dse_screen_fill(&s, &tiny)); // one point has no top and bottom
    dse_vector_destroy(&tiny);
}

// one slit: the screen ends exactly on the second dark band.
static void test_one_slit_screen_ends_on_a_dark_band(void) {
    s.slit_count = 1;
    double sin_edge = 2.0 * s.wavelength / s.slit_width;
    double expected = s.screen_distance * tan(asin(sin_edge));
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, expected, dse_screen_half_width(&s));
    TEST_ASSERT_TRUE(dse_screen_fill(&s, &screen));
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, 0.0, dse_vector_get(&screen, 0));
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, 0.0, dse_vector_get(&screen, POINTS - 1));
}

// slits far apart make many thin fringes, so the screen shows only ten on each side.
static void test_screen_shows_at_most_ten_fringes(void) {
    s.slit_distance = 5e-3;
    double sin_edge = DSE_MAX_FRINGES * s.wavelength / s.slit_distance;
    double expected = s.screen_distance * tan(asin(sin_edge));
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, expected, dse_screen_half_width(&s));
}

// a slit narrower than the wavelength spreads the wave almost sideways.
static void test_screen_stops_at_30_degrees(void) {
    s.slit_count = 1;
    s.slit_width = DSE_MIN_SLIT_SIZE;
    double expected = s.screen_distance / sqrt(3.0); // tan 30 degrees = 1 / sqrt(3)
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, expected, dse_screen_half_width(&s));
}

// like a real screen: its size stays the same when the light or the distance changes.
static void test_screen_size_ignores_wavelength_and_distance(void) {
    double half_width = dse_screen_half_width(&s);
    s.wavelength = DSE_MAX_WAVELENGTH;
    s.screen_distance = 5.0;
    TEST_ASSERT_EQUAL_DOUBLE(half_width, dse_screen_half_width(&s));
}

// on the same screen, longer waves or a screen further away give wider fringes, so fewer fit.
static void test_wider_fringes_for_longer_waves_and_further_screens(void) {
    dse_screen_fill(&s, &screen);
    int fringes_before = bright_fringes();

    s.wavelength = DSE_MAX_WAVELENGTH;
    dse_screen_fill(&s, &screen);
    TEST_ASSERT_TRUE(bright_fringes() < fringes_before);

    s = dse_settings_default();
    s.screen_distance = 2.0;
    dse_screen_fill(&s, &screen);
    TEST_ASSERT_TRUE(bright_fringes() < fringes_before);
}

static void test_screen_holds_the_pattern(void) {
    TEST_ASSERT_TRUE(dse_screen_fill(&s, &screen));
    double half_width = dse_screen_half_width(&s);
    for (int i = 0; i < POINTS; i++) {
        double height = -half_width + 2.0 * half_width * i / (POINTS - 1);
        TEST_ASSERT_DOUBLE_WITHIN(1e-12, dse_brightness(&s, height), dse_vector_get(&screen, i));
        TEST_ASSERT_DOUBLE_WITHIN(1e-12, dse_vector_get(&screen, i), dse_vector_get(&screen, POINTS - 1 - i));
    }
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, 1.0, dse_vector_get(&screen, MIDDLE));
}

// the detector does not make light disappear: it only fills the dark fringes
// with the light that was in the bright ones.
static void test_detector_moves_light_but_does_not_lose_it(void) {
    for (int n = 1; n <= 5; n++) {
        s.slit_count = n;
        s.detector_on = false;
        dse_screen_fill(&s, &screen);
        double without_detector = total_light();
        s.detector_on = true;
        dse_screen_fill(&s, &screen);
        double with_detector = total_light();
        // the same within 0.1 %. we measured about 0.001 %, from the screen having an edge.
        TEST_ASSERT_DOUBLE_WITHIN(0.001 * without_detector, without_detector, with_detector);
    }
}

// electrons, like in joensson's experiment: the whole screen is only micrometres wide.
static void test_electron_screen(void) {
    s.source = DSE_ELECTRONS;
    s.slit_width = 0.5e-6;
    s.slit_distance = 2e-6;
    double half_width = dse_screen_half_width(&s);
    TEST_ASSERT_TRUE(half_width > 1e-6 && half_width < 100e-6);
    TEST_ASSERT_TRUE(dse_screen_fill(&s, &screen));
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, 1.0, dse_vector_get(&screen, MIDDLE));
    for (int i = 0; i < POINTS; i++) {
        double value = dse_vector_get(&screen, i);
        TEST_ASSERT_TRUE(value >= 0.0 && value <= 1.0 + 1e-12);
    }
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_bad_input_is_refused);
    RUN_TEST(test_one_slit_screen_ends_on_a_dark_band);
    RUN_TEST(test_screen_shows_at_most_ten_fringes);
    RUN_TEST(test_screen_stops_at_30_degrees);
    RUN_TEST(test_screen_size_ignores_wavelength_and_distance);
    RUN_TEST(test_wider_fringes_for_longer_waves_and_further_screens);
    RUN_TEST(test_screen_holds_the_pattern);
    RUN_TEST(test_detector_moves_light_but_does_not_lose_it);
    RUN_TEST(test_electron_screen);
    return UNITY_END();
}
