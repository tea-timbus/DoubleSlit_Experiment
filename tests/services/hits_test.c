#include "hits.h"

#include <math.h>
#include <unity.h>

// a small screen of three points, and an empty plate, for every test.
static dse_vector screen;
static dse_hits hits;

void setUp(void) {
    dse_vector_create(&screen, 3);
    dse_vector_set(&screen, 0, 1.0);
    dse_vector_set(&screen, 1, 0.5);
    dse_vector_set(&screen, 2, 1.0);
    dse_hits_create(&hits, 1);
}

void tearDown(void) {
    dse_hits_destroy(&hits);
    dse_vector_destroy(&screen);
}

static void test_new_plate_is_empty(void) {
    TEST_ASSERT_NOT_NULL(hits.list);
    TEST_ASSERT_EQUAL_INT(0, hits.count);
}

static void test_adding_gives_that_many_hits(void) {
    int added = dse_hits_add(&hits, &screen, 500);
    TEST_ASSERT_EQUAL_INT(500, added);
    added = dse_hits_add(&hits, &screen, 250);
    TEST_ASSERT_EQUAL_INT(250, added);
    TEST_ASSERT_EQUAL_INT(750, hits.count);
}

static void test_every_hit_is_on_the_screen(void) {
    dse_hits_add(&hits, &screen, 1000);
    for (int i = 0; i < hits.count; i++) {
        TEST_ASSERT_TRUE(hits.list[i].column >= 0 && hits.list[i].column < screen.size);
        TEST_ASSERT_TRUE(hits.list[i].spread >= 0.0 && hits.list[i].spread < 1.0);
    }
}

static void test_dark_points_get_no_hits(void) {
    dse_vector_set(&screen, 0, 0.0);
    dse_vector_set(&screen, 2, 0.0);
    dse_hits_add(&hits, &screen, 100);
    for (int i = 0; i < hits.count; i++) {
        TEST_ASSERT_EQUAL_INT(1, hits.list[i].column);
    }
}

static void test_clear_empties_the_plate(void) {
    dse_hits_add(&hits, &screen, 100);
    dse_hits_clear(&hits);
    TEST_ASSERT_EQUAL_INT(0, hits.count);
    int added = dse_hits_add(&hits, &screen, 10);
    TEST_ASSERT_EQUAL_INT(10, added);
}

static void test_same_seed_gives_same_hits(void) {
    dse_hits other;
    dse_hits_create(&other, 1);
    dse_hits_add(&hits, &screen, 100);
    dse_hits_add(&other, &screen, 100);
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL_INT(hits.list[i].column, other.list[i].column);
        TEST_ASSERT_EQUAL_DOUBLE(hits.list[i].spread, other.list[i].spread);
    }
    dse_hits_destroy(&other);
}

static void test_plate_stops_when_full(void) {
    int added = dse_hits_add(&hits, &screen, DSE_MAX_HITS + 10);
    TEST_ASSERT_EQUAL_INT(DSE_MAX_HITS, added);
    added = dse_hits_add(&hits, &screen, 1);
    TEST_ASSERT_EQUAL_INT(0, added);
    TEST_ASSERT_EQUAL_INT(DSE_MAX_HITS, hits.count);
}

static void test_bad_input_adds_nothing(void) {
    int added = dse_hits_add(&hits, &screen, 0);
    TEST_ASSERT_EQUAL_INT(0, added);
    added = dse_hits_add(&hits, &screen, -5);
    TEST_ASSERT_EQUAL_INT(0, added);
    dse_vector_set(&screen, 1, NAN);
    added = dse_hits_add(&hits, &screen, 10);
    TEST_ASSERT_EQUAL_INT(0, added);
    TEST_ASSERT_EQUAL_INT(0, hits.count);
}

static void test_destroyed_plate_adds_nothing(void) {
    dse_hits_destroy(&hits);
    int added = dse_hits_add(&hits, &screen, 10);
    TEST_ASSERT_EQUAL_INT(0, added);
    TEST_ASSERT_EQUAL_INT(0, hits.count);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_new_plate_is_empty);
    RUN_TEST(test_adding_gives_that_many_hits);
    RUN_TEST(test_every_hit_is_on_the_screen);
    RUN_TEST(test_dark_points_get_no_hits);
    RUN_TEST(test_clear_empties_the_plate);
    RUN_TEST(test_same_seed_gives_same_hits);
    RUN_TEST(test_plate_stops_when_full);
    RUN_TEST(test_bad_input_adds_nothing);
    RUN_TEST(test_destroyed_plate_adds_nothing);
    return UNITY_END();
}
