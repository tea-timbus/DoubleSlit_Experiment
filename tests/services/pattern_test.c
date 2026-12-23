#include "pattern.h"

#include "complex_number.h"
#include "physics.h"

#include <math.h>
#include <unity.h>

// every test starts from the default settings: green light, two slits.
static dse_settings s;

void setUp(void) {
    s = dse_settings_default();
}

void tearDown(void) {}

// the height on the screen where the rays leave the slits with this sine of their angle.
static double height_at(double sin_angle) {
    return s.screen_distance * sin_angle / sqrt(1.0 - sin_angle * sin_angle);
}

// the textbook (fraunhofer) formula for the same pattern, to compare with.
static double textbook(double sin_angle) {
    double wavelength = dse_wavelength(&s);
    double beta = DSE_PI * s.slit_width * sin_angle / wavelength;
    double alpha = DSE_PI * s.slit_distance * sin_angle / wavelength;
    double one_slit = beta == 0.0 ? 1.0 : pow(sin(beta) / beta, 2);
    double n = s.slit_count;
    if (s.detector_on) {
        return one_slit / n;
    }
    double many_slits = fabs(sin(alpha)) < 1e-9 ? 1.0 : pow(sin(n * alpha) / (n * sin(alpha)), 2);
    return one_slit * many_slits;
}

// compares our result with the textbook at 401 places, up to the third dark band of one slit.
static void check_against_textbook(void) {
    double widest = 3.0 * dse_wavelength(&s) / s.slit_width;
    for (int i = -200; i <= 200; i++) {
        double sin_angle = widest * i / 200.0;
        TEST_ASSERT_DOUBLE_WITHIN(0.001, textbook(sin_angle), dse_brightness(&s, height_at(sin_angle)));
    }
}

static void test_wavelength_of_light_and_electrons(void) {
    TEST_ASSERT_EQUAL_DOUBLE(532e-9, dse_wavelength(&s));
    s.source = DSE_ELECTRONS;
    double expected = 0.0;
    dse_electron_wavelength(s.voltage, &expected);
    TEST_ASSERT_EQUAL_DOUBLE(expected, dse_wavelength(&s));
}

static void test_bad_input_gives_nan(void) {
    TEST_ASSERT_TRUE(isnan(dse_brightness(&s, NAN)));
    TEST_ASSERT_TRUE(isnan(dse_brightness(&s, INFINITY)));
    s.slit_count = 0;
    TEST_ASSERT_TRUE(isnan(dse_wavelength(&s)));
    TEST_ASSERT_TRUE(isnan(dse_brightness(&s, 0.0)));
}

// in the middle every way has the same length, so all waves arrive in step.
static void test_middle_is_brightest(void) {
    for (int n = 1; n <= 5; n++) {
        s.slit_count = n;
        TEST_ASSERT_DOUBLE_WITHIN(1e-12, 1.0, dse_brightness(&s, 0.0));
    }
}

static void test_pattern_is_the_same_on_both_sides(void) {
    for (int i = 1; i <= 100; i++) {
        double height = i * 0.1e-3;
        TEST_ASSERT_DOUBLE_WITHIN(1e-12, dse_brightness(&s, height), dse_brightness(&s, -height));
    }
}

// bright where the ways from the two slits differ by whole wavelengths (d sin = m wavelength),
// dark exactly halfway between, where they differ by half a wavelength more.
static void test_bright_and_dark_fringes_of_two_slits(void) {
    for (int m = 0; m <= 2; m++) {
        double bright = m * s.wavelength / s.slit_distance;
        double dark = (m + 0.5) * s.wavelength / s.slit_distance;
        TEST_ASSERT_DOUBLE_WITHIN(0.001, textbook(bright), dse_brightness(&s, height_at(bright)));
        TEST_ASSERT_DOUBLE_WITHIN(1e-12, 0.0, dse_brightness(&s, height_at(dark)));
    }
}

// one slit is dark where the top and bottom halves of the slit cancel (a sin = m wavelength).
static void test_dark_bands_of_one_slit(void) {
    s.slit_count = 1;
    for (int m = 1; m <= 3; m++) {
        double dark = m * s.wavelength / s.slit_width;
        TEST_ASSERT_DOUBLE_WITHIN(1e-12, 0.0, dse_brightness(&s, height_at(dark)));
    }
}

static void test_matches_the_textbook_for_one_to_five_slits(void) {
    for (int n = 1; n <= 5; n++) {
        s.slit_count = n;
        check_against_textbook();
    }
}

// with the detector the dark fringes fill up, and what is left is the pattern of one slit.
static void test_detector_removes_the_fringes(void) {
    s.detector_on = true;
    double dark = 0.5 * s.wavelength / s.slit_distance;
    TEST_ASSERT_TRUE(dse_brightness(&s, height_at(dark)) > 0.4);
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, 0.5, dse_brightness(&s, 0.0)); // the light is spread over both slits
    check_against_textbook();
}

// electrons need much smaller slits, like in joensson's experiment from 1961.
static void test_electrons_make_fringes_too(void) {
    s.source = DSE_ELECTRONS;
    s.slit_width = 0.5e-6;
    s.slit_distance = 2e-6;
    double dark = 0.5 * dse_wavelength(&s) / s.slit_distance;
    TEST_ASSERT_DOUBLE_WITHIN(1e-12, 0.0, dse_brightness(&s, height_at(dark)));
    check_against_textbook();
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_wavelength_of_light_and_electrons);
    RUN_TEST(test_bad_input_gives_nan);
    RUN_TEST(test_middle_is_brightest);
    RUN_TEST(test_pattern_is_the_same_on_both_sides);
    RUN_TEST(test_bright_and_dark_fringes_of_two_slits);
    RUN_TEST(test_dark_bands_of_one_slit);
    RUN_TEST(test_matches_the_textbook_for_one_to_five_slits);
    RUN_TEST(test_detector_removes_the_fringes);
    RUN_TEST(test_electrons_make_fringes_too);
    return UNITY_END();
}
