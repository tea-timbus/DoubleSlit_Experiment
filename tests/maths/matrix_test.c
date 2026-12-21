#include "matrix.h"

#include <math.h>
#include <unity.h>

#define TOLERANCE 1e-12

// two matrices that every test can use:
// a = | 1 2 3 |    b = | 1 2 |
//     | 4 5 6 |        | 3 4 |
//                      | 5 6 |
static dse_matrix a;
static dse_matrix b;

// fills a matrix row by row with 1, 2, 3 and so on.
static void fill(dse_matrix *m) {
    double next = 1.0;
    for (int row = 0; row < m->rows; row++) {
        for (int column = 0; column < m->columns; column++) {
            dse_matrix_set(m, row, column, next);
            next++;
        }
    }
}

void setUp(void) {
    dse_matrix_create(&a, 2, 3);
    dse_matrix_create(&b, 3, 2);
    fill(&a);
    fill(&b);
}

void tearDown(void) {
    dse_matrix_destroy(&a);
    dse_matrix_destroy(&b);
}

static void test_new_matrix_is_filled_with_zeros(void) {
    dse_matrix m;
    TEST_ASSERT_TRUE(dse_matrix_create(&m, 2, 2));
    TEST_ASSERT_EQUAL_INT(2, m.rows);
    TEST_ASSERT_EQUAL_INT(2, m.columns);
    for (int i = 0; i < 4; i++) {
        TEST_ASSERT_EQUAL_DOUBLE(0.0, dse_matrix_get(&m, i / 2, i % 2));
    }
    dse_matrix_destroy(&m);
}

static void test_bad_size_is_refused(void) {
    dse_matrix m;
    TEST_ASSERT_FALSE(dse_matrix_create(&m, 0, 3));
    TEST_ASSERT_FALSE(dse_matrix_create(&m, 3, -1));
    TEST_ASSERT_EQUAL_INT(0, m.rows);
    TEST_ASSERT_EQUAL_INT(0, m.columns);
}

static void test_destroy_twice_is_safe(void) {
    dse_matrix_destroy(&a);
    dse_matrix_destroy(&a);
    TEST_ASSERT_EQUAL_INT(0, a.rows);
    TEST_ASSERT_NULL(a.values);
}

static void test_get_and_set(void) {
    TEST_ASSERT_TRUE(dse_matrix_set(&a, 1, 0, 9.0));
    TEST_ASSERT_EQUAL_DOUBLE(9.0, dse_matrix_get(&a, 1, 0));
    TEST_ASSERT_EQUAL_DOUBLE(3.0, dse_matrix_get(&a, 0, 2)); // the others stay the same
}

static void test_bad_place_is_refused(void) {
    int bad[4][2] = {{-1, 0}, {2, 0}, {0, -1}, {0, 3}};
    for (int i = 0; i < 4; i++) {
        TEST_ASSERT_TRUE(isnan(dse_matrix_get(&a, bad[i][0], bad[i][1])));
        TEST_ASSERT_FALSE(dse_matrix_set(&a, bad[i][0], bad[i][1], 9.0));
    }
}

static void test_multiply_vector(void) {
    dse_vector v;
    dse_vector result;
    dse_vector_create(&v, 3);
    dse_vector_create(&result, 2);
    dse_vector_set(&v, 0, 1.0);
    dse_vector_set(&v, 2, -1.0);
    TEST_ASSERT_TRUE(dse_matrix_multiply_vector(&a, &v, &result));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, -2.0, dse_vector_get(&result, 0));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, -2.0, dse_vector_get(&result, 1));
    TEST_ASSERT_FALSE(dse_matrix_multiply_vector(&b, &v, &result)); // sizes do not fit
    dse_vector_destroy(&v);
    dse_vector_destroy(&result);
}

static void test_multiply(void) {
    dse_matrix result;
    dse_matrix_create(&result, 2, 2);
    TEST_ASSERT_TRUE(dse_matrix_multiply(&a, &b, &result));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, 22.0, dse_matrix_get(&result, 0, 0));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, 28.0, dse_matrix_get(&result, 0, 1));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, 49.0, dse_matrix_get(&result, 1, 0));
    TEST_ASSERT_DOUBLE_WITHIN(TOLERANCE, 64.0, dse_matrix_get(&result, 1, 1));
    TEST_ASSERT_FALSE(dse_matrix_multiply(&a, &a, &result)); // sizes do not fit
    dse_matrix_destroy(&result);
}

static void test_result_must_be_a_different_object(void) {
    dse_matrix square;
    dse_vector v;
    dse_matrix_create(&square, 2, 2);
    dse_vector_create(&v, 2);
    TEST_ASSERT_FALSE(dse_matrix_multiply(&square, &square, &square));
    TEST_ASSERT_FALSE(dse_matrix_multiply_vector(&square, &v, &v));
    dse_matrix_destroy(&square);
    dse_vector_destroy(&v);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_new_matrix_is_filled_with_zeros);
    RUN_TEST(test_bad_size_is_refused);
    RUN_TEST(test_destroy_twice_is_safe);
    RUN_TEST(test_get_and_set);
    RUN_TEST(test_bad_place_is_refused);
    RUN_TEST(test_multiply_vector);
    RUN_TEST(test_multiply);
    RUN_TEST(test_result_must_be_a_different_object);
    return UNITY_END();
}
