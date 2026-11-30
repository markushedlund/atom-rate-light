#include <unity.h>

#include "palette.h"

using palette::colorFor;
using tou::Period;

void setUp() {}
void tearDown() {}

// The dimmest brightness level used by the firmware.
constexpr uint8_t kDim = 3;

static void test_amber_keeps_green_when_dim() {
    const palette::Rgb amber = colorFor(Period::OffPeak, kDim);
    TEST_ASSERT_EQUAL(3, amber.r);
    TEST_ASSERT_EQUAL(2, amber.g);
    TEST_ASSERT_EQUAL(0, amber.b);
}

static void test_dim_amber_differs_from_dim_red() {
    const palette::Rgb amber = colorFor(Period::OffPeak, kDim);
    const palette::Rgb red = colorFor(Period::OnPeak, kDim);
    TEST_ASSERT_EQUAL(0, red.g);
    TEST_ASSERT_NOT_EQUAL(red.g, amber.g);
}

static void test_lit_channel_never_rounds_to_zero() {
    const palette::Rgb c = palette::scaled({255, 1, 0}, 1);
    TEST_ASSERT_EQUAL(1, c.r);
    TEST_ASSERT_EQUAL(1, c.g);
    TEST_ASSERT_EQUAL(0, c.b);
}

static void test_full_level_is_unchanged() {
    const palette::Rgb green = colorFor(Period::SuperOffPeak, 255);
    TEST_ASSERT_EQUAL(0, green.r);
    TEST_ASSERT_EQUAL(255, green.g);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_amber_keeps_green_when_dim);
    RUN_TEST(test_dim_amber_differs_from_dim_red);
    RUN_TEST(test_lit_channel_never_rounds_to_zero);
    RUN_TEST(test_full_level_is_unchanged);
    return UNITY_END();
}
