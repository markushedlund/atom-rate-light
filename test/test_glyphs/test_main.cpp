#include <unity.h>

#include <string>

#include "glyphs.h"

void setUp() {}
void tearDown() {}

static std::string render(uint32_t mask) {
    std::string out;
    for (int row = 0; row < glyphs::kSide; ++row) {
        for (int col = 0; col < glyphs::kSide; ++col) out += glyphs::lit(mask, row, col) ? '#' : '.';
        out += '\n';
    }
    return out;
}

static void test_single_digit_is_centered() {
    TEST_ASSERT_EQUAL_STRING(
        ".#.#.\n"
        ".#.#.\n"
        ".###.\n"
        "...#.\n"
        "...#.\n",
        render(glyphs::hourMask(16)).c_str());
}

static void test_two_digit_hours_use_left_bar() {
    TEST_ASSERT_EQUAL_STRING(
        "#.###\n"
        "#...#\n"
        "#.###\n"
        "#.#..\n"
        "#.###\n",
        render(glyphs::hourMask(0)).c_str());  // midnight = 12
    TEST_ASSERT_EQUAL(glyphs::hourMask(0), glyphs::hourMask(12));
    TEST_ASSERT_EQUAL(glyphs::hourMask(22), glyphs::hourMask(10));
}

static void test_pm_hours_wrap() {
    for (int h = 1; h < 12; ++h) TEST_ASSERT_EQUAL(glyphs::hourMask(h), glyphs::hourMask(h + 12));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_single_digit_is_centered);
    RUN_TEST(test_two_digit_hours_use_left_bar);
    RUN_TEST(test_pm_hours_wrap);
    return UNITY_END();
}
