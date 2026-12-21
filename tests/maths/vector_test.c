#include "vector.h"

#include <math.h>
#include <unity.h>

#define TOLERANCE 1e-12

// two vectors that every test can use: a = (1, 2, 3) and b = (4, 5, 6).
static dse_vector a;
static dse_vector b;

// unity runs this before every test.
void setUp(void) {
    dse_vector_create(&a, 3);
    dse_vector_create(&b, 3);
    for (int i = 0; i < 3; i++) {
        dse_vector_set(&a, i, i + 1.0);
        dse_vector_set(&b, i, i + 4.0);
    }
}

// unity runs this after every test.
void tearDown(void) {
    dse_vector_destroy(&a);
    dse_vector_destroy(&b);
}

// checks all three values of a vector.
static void check(double x, double y, double z, const dse_vector *v) {
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, x, dse_vector_get(v, 0));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, y, dse_vector_get(v, 1));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, z, dse_vector_get(v, 2));
}

static void test_new_vector_is_filled_with_zeros(void) {
    dse_vector v;
    TEST_ASSERT_TRUE(dse_vector_create(&v, 3));
    TEST_ASSERT_EQUAL_INT(3, v.size);
    check(0.0, 0.0, 0.0, &v);
    dse_vector_destroy(&v);
}

static void test_bad_size_is_refused(void) {
    dse_vector v;
    TEST_ASSERT_FALSE(dse_vector_create(&v, 0));
    TEST_ASSERT_FALSE(dse_vector_create(&v, -5));
    TEST_ASSERT_EQUAL_INT(0, v.size);
}

static void test_destroy_twice_is_safe(void) {
    dse_vector_destroy(&a);
    dse_vector_destroy(&a);
    TEST_ASSERT_EQUAL_INT(0, a.size);
    TEST_ASSERT_NULL(a.values);
}

static void test_get_and_set(void) {
    TEST_ASSERT_TRUE(dse_vector_set(&a, 1, 9.0));
    check(1.0, 9.0, 3.0, &a);
}

static void test_bad_position_is_refused(void) {
    TEST_ASSERT_TRUE(isnan(dse_vector_get(&a, -1)));
    TEST_ASSERT_TRUE(isnan(dse_vector_get(&a, 3)));
    TEST_ASSERT_FALSE(dse_vector_set(&a, -1, 9.0));
    TEST_ASSERT_FALSE(dse_vector_set(&a, 3, 9.0));
    check(1.0, 2.0, 3.0, &a); // nothing changed
}

static void test_add(void) {
    TEST_ASSERT_TRUE(dse_vector_add(&a, &b, &a));
    check(5.0, 7.0, 9.0, &a);
}

static void test_scale(void) {
    dse_vector_scale(&a, -2.0);
    check(-2.0, -4.0, -6.0, &a);
}

static void test_dot(void) {
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, 32.0, dse_vector_dot(&a, &b));
}

static void test_different_sizes_are_refused(void) {
    dse_vector small;
    dse_vector_create(&small, 2);
    TEST_ASSERT_FALSE(dse_vector_add(&a, &small, &a));
    TEST_ASSERT_FALSE(dse_vector_add(&a, &b, &small));
    TEST_ASSERT_TRUE(isnan(dse_vector_dot(&a, &small)));
    dse_vector_destroy(&small);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_new_vector_is_filled_with_zeros);
    RUN_TEST(test_bad_size_is_refused);
    RUN_TEST(test_destroy_twice_is_safe);
    RUN_TEST(test_get_and_set);
    RUN_TEST(test_bad_position_is_refused);
    RUN_TEST(test_add);
    RUN_TEST(test_scale);
    RUN_TEST(test_dot);
    RUN_TEST(test_different_sizes_are_refused);
    return UNITY_END();
}
