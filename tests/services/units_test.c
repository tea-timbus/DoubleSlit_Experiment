#include "units.h"

#include <math.h>
#include <unity.h>

// room for the text, and a spare place at the end that must never be written.
static char text[33];

void setUp(void) {
    text[32] = 'x';
}

void tearDown(void) {
    TEST_ASSERT_EQUAL_CHAR('x', text[32]);
}

static void check(const char *expected, double metres) {
    dse_length_text(metres, text, 32);
    TEST_ASSERT_EQUAL_STRING(expected, text);
}

static void test_every_unit(void) {
    check("1.5 m", 1.5);
    check("21.3 mm", 0.021285);
    check("250 um", 0.25e-3);
    check("532 nm", 532e-9);
    check("0.00548 nm", 5.48e-12);
}

static void test_sign_is_kept(void) {
    check("-21.3 mm", -0.021285);
    check("0 nm", 0.0);
}

// 0.99999 mm would round to "1e+03 um", so it is shown as 1 mm instead.
static void test_almost_the_next_unit(void) {
    check("1 mm", 0.99999e-3);
    check("1 um", 0.99999e-6);
    check("1 m", 0.99999);
    check("999 um", 0.999e-3);
}

static void test_garbage_gives_a_question_mark(void) {
    check("?", NAN);
    check("?", INFINITY);
    check("?", -INFINITY);
}

static void test_text_never_runs_past_its_room(void) {
    dse_length_text(0.25e-3, text, 4);
    TEST_ASSERT_EQUAL_STRING("250", text); // 3 letters and the closing zero
    text[0] = 'a';
    dse_length_text(0.25e-3, text, 0);
    TEST_ASSERT_EQUAL_CHAR('a', text[0]); // no room, so nothing was written
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_every_unit);
    RUN_TEST(test_sign_is_kept);
    RUN_TEST(test_almost_the_next_unit);
    RUN_TEST(test_garbage_gives_a_question_mark);
    RUN_TEST(test_text_never_runs_past_its_room);
    return UNITY_END();
}
