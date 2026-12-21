#include "dse/maths/compare.h"

#include <math.h>
#include <unity.h>

#define TOLERANCE 1e-12

// unity calls these two before and after every test. we don't need them yet.
void setUp(void) {}
void tearDown(void) {}

static void test_same_numbers_are_equal(void) {
    TEST_ASSERT_TRUE(dse_nearly_equal(0.0, 0.0, TOLERANCE));
    TEST_ASSERT_TRUE(dse_nearly_equal(-3.5, -3.5, TOLERANCE));
}

static void test_different_numbers_are_not_equal(void) {
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, 1.1, TOLERANCE));
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, -1.0, TOLERANCE));
}

static void test_rounding_error_is_ignored(void) {
    // 0.1 + 0.2 is stored as 0.30000000000000004, so == says they differ.
    TEST_ASSERT_FALSE(0.1 + 0.2 == 0.3);
    TEST_ASSERT_TRUE(dse_nearly_equal(0.1 + 0.2, 0.3, TOLERANCE));
}

static void test_limit_near_zero(void) {
    TEST_ASSERT_TRUE(dse_nearly_equal(0.0, 1e-12, TOLERANCE));  // exactly on the limit
    TEST_ASSERT_FALSE(dse_nearly_equal(0.0, 2e-12, TOLERANCE)); // just past it
}

static void test_tolerance_grows_with_large_numbers(void) {
    // at 1e20 the allowed difference is 1e-12 * 1e20 = 1e8.
    TEST_ASSERT_TRUE(dse_nearly_equal(1e20, 1e20 + 1e7, TOLERANCE));
    TEST_ASSERT_FALSE(dse_nearly_equal(1e20, 1e20 + 1e9, TOLERANCE));
}

static void test_zero_tolerance_means_exactly_equal(void) {
    TEST_ASSERT_TRUE(dse_nearly_equal(1.0, 1.0, 0.0));
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, nextafter(1.0, 2.0), 0.0)); // the very next number
}

static void test_nan_is_never_equal(void) {
    TEST_ASSERT_FALSE(dse_nearly_equal(NAN, NAN, TOLERANCE));
    TEST_ASSERT_FALSE(dse_nearly_equal(NAN, 1.0, TOLERANCE));
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, NAN, TOLERANCE));
}

static void test_infinity_only_equals_itself(void) {
    TEST_ASSERT_TRUE(dse_nearly_equal(INFINITY, INFINITY, TOLERANCE));
    TEST_ASSERT_FALSE(dse_nearly_equal(INFINITY, -INFINITY, TOLERANCE));
    TEST_ASSERT_FALSE(dse_nearly_equal(INFINITY, 1e308, TOLERANCE));
}

static void test_huge_opposite_numbers_are_not_equal(void) {
    // the difference is too big for a double and becomes infinity.
    TEST_ASSERT_FALSE(dse_nearly_equal(1e308, -1e308, TOLERANCE));
}

static void test_invalid_tolerance_gives_false(void) {
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, 1.0, -1e-12));
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, 1.0, NAN));
    TEST_ASSERT_FALSE(dse_nearly_equal(1.0, 1.0, INFINITY));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_same_numbers_are_equal);
    RUN_TEST(test_different_numbers_are_not_equal);
    RUN_TEST(test_rounding_error_is_ignored);
    RUN_TEST(test_limit_near_zero);
    RUN_TEST(test_tolerance_grows_with_large_numbers);
    RUN_TEST(test_zero_tolerance_means_exactly_equal);
    RUN_TEST(test_nan_is_never_equal);
    RUN_TEST(test_infinity_only_equals_itself);
    RUN_TEST(test_huge_opposite_numbers_are_not_equal);
    RUN_TEST(test_invalid_tolerance_gives_false);
    return UNITY_END();
}
