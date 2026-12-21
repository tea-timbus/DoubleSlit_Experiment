#include "complex_number.h"

#include <unity.h>

#define TOLERANCE 1e-12

void setUp(void) {}
void tearDown(void) {}

// checks both parts of a complex number.
static void check(double expected_re, double expected_im, dse_complex actual) {
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, expected_re, actual.re);
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, expected_im, actual.im);
}

static void test_add(void) {
    dse_complex a = {1.0, 2.0};
    dse_complex b = {3.0, -5.0};
    check(4.0, -3.0, dse_complex_add(a, b));
}

static void test_opposite_numbers_cancel_out(void) {
    dse_complex a = {1.5, -2.5};
    dse_complex b = {-1.5, 2.5};
    check(0.0, 0.0, dse_complex_add(a, b));
}

static void test_subtract(void) {
    dse_complex a = {1.0, 2.0};
    dse_complex b = {3.0, -5.0};
    check(-2.0, 7.0, dse_complex_subtract(a, b));
}

static void test_multiply(void) {
    dse_complex a = {1.0, 2.0};
    dse_complex b = {3.0, 4.0};
    check(-5.0, 10.0, dse_complex_multiply(a, b));
}

static void test_i_times_i_is_minus_one(void) {
    dse_complex i = {0.0, 1.0};
    check(-1.0, 0.0, dse_complex_multiply(i, i));
}

static void test_multiply_by_one_changes_nothing(void) {
    dse_complex a = {1.5, -2.5};
    dse_complex one = {1.0, 0.0};
    check(1.5, -2.5, dse_complex_multiply(a, one));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_add);
    RUN_TEST(test_opposite_numbers_cancel_out);
    RUN_TEST(test_subtract);
    RUN_TEST(test_multiply);
    RUN_TEST(test_i_times_i_is_minus_one);
    RUN_TEST(test_multiply_by_one_changes_nothing);
    return UNITY_END();
}
