#include "physics.h"

#include <math.h>
#include <unity.h>

void setUp(void) {}

void tearDown(void) {}

// worked out by hand: h / sqrt(2 * mass * charge * 100) = 1.2264e-10 m, about 0.12 nm.
static void test_wavelength_at_100_volts(void) {
    double wavelength = 0.0;
    TEST_ASSERT_TRUE(dse_electron_wavelength(100.0, &wavelength));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001e-10, 1.2264e-10, wavelength);
}

// four times the voltage gives twice the momentum, so half the wavelength.
static void test_more_voltage_gives_shorter_waves(void) {
    double low = 0.0;
    double high = 0.0;
    dse_electron_wavelength(1000.0, &low);
    dse_electron_wavelength(4000.0, &high);
    TEST_ASSERT_DOUBLE_WITHIN(1e-24, low / 2.0, high);
}

// electrons have much shorter waves than light: green light is about 530 nm.
static void test_electrons_are_much_shorter_than_light(void) {
    double wavelength = 0.0;
    dse_electron_wavelength(50000.0, &wavelength);
    TEST_ASSERT_DOUBLE_WITHIN(0.01e-12, 5.48e-12, wavelength);
    TEST_ASSERT_TRUE(530e-9 / wavelength > 90000.0);
}

static void test_bad_voltage_is_refused(void) {
    double wavelength = 7.0;
    TEST_ASSERT_FALSE(dse_electron_wavelength(0.0, &wavelength));
    TEST_ASSERT_FALSE(dse_electron_wavelength(-100.0, &wavelength));
    TEST_ASSERT_FALSE(dse_electron_wavelength(NAN, &wavelength));
    TEST_ASSERT_FALSE(dse_electron_wavelength(INFINITY, &wavelength));
    TEST_ASSERT_EQUAL_DOUBLE(7.0, wavelength); // left as it was
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_wavelength_at_100_volts);
    RUN_TEST(test_more_voltage_gives_shorter_waves);
    RUN_TEST(test_electrons_are_much_shorter_than_light);
    RUN_TEST(test_bad_voltage_is_refused);
    return UNITY_END();
}
