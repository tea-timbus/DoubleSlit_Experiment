#include "random.h"

#include <unity.h>

#define COUNT 100000

void setUp(void) {}

void tearDown(void) {}

// worked out by hand: from seed 0 the state becomes 1442695040888963407,
// and that divided by 2^64 is 0.0782087.
static void test_first_number_from_seed_0(void) {
    dse_random r = dse_random_start(0);
    double first = dse_random_next(&r);
    TEST_ASSERT_DOUBLE_WITHIN(1e-7, 0.0782087, first);
}

static void test_same_seed_gives_same_numbers(void) {
    dse_random a = dse_random_start(42);
    dse_random b = dse_random_start(42);
    for (int i = 0; i < 100; i++) {
        // first into variables: a test macro may use its values more than once.
        double from_a = dse_random_next(&a);
        double from_b = dse_random_next(&b);
        TEST_ASSERT_EQUAL_DOUBLE(from_a, from_b);
    }
}

static void test_different_seeds_give_different_numbers(void) {
    dse_random a = dse_random_start(1);
    dse_random b = dse_random_start(2);
    int same = 0;
    for (int i = 0; i < 100; i++) {
        if (dse_random_next(&a) == dse_random_next(&b)) {
            same++;
        }
    }
    TEST_ASSERT_EQUAL_INT(0, same);
}

static void test_numbers_stay_between_0_and_1(void) {
    dse_random r = dse_random_start(7);
    for (int i = 0; i < COUNT; i++) {
        double x = dse_random_next(&r);
        TEST_ASSERT_TRUE(x >= 0.0 && x < 1.0);
    }
}

// split 0 to 1 into 10 equal boxes: each box should get about a tenth of the numbers.
// with 100000 numbers a box is usually within 100 of 10000, so 500 is a safe limit.
static void test_numbers_are_spread_evenly(void) {
    dse_random r = dse_random_start(2026);
    int boxes[10] = {0};
    double sum = 0.0;
    for (int i = 0; i < COUNT; i++) {
        double x = dse_random_next(&r);
        boxes[(int)(x * 10)]++;
        sum += x;
    }
    for (int box = 0; box < 10; box++) {
        TEST_ASSERT_INT_WITHIN(500, COUNT / 10, boxes[box]);
    }
    TEST_ASSERT_DOUBLE_WITHIN(0.005, 0.5, sum / COUNT); // the average
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_first_number_from_seed_0);
    RUN_TEST(test_same_seed_gives_same_numbers);
    RUN_TEST(test_different_seeds_give_different_numbers);
    RUN_TEST(test_numbers_stay_between_0_and_1);
    RUN_TEST(test_numbers_are_spread_evenly);
    return UNITY_END();
}
