#include <unity.h>

#include <cstdio>
#include <initializer_list>

#include "expected_holidays.h"
#include "tou.h"

using tou::Period;
using tou::periodAt;

void setUp() {}
void tearDown() {}

static bool expectedHoliday(int y, int m, int d) {
    for (const auto& h : kExpectedHolidays) {
        if (h[0] == y && h[1] == m && h[2] == d) return true;
    }
    return false;
}

static void test_weekday_known_dates() {
    TEST_ASSERT_EQUAL(0, tou::weekday(2026, 11, 29));  // Sunday
    TEST_ASSERT_EQUAL(4, tou::weekday(2026, 11, 26));  // Thanksgiving, Thursday
    TEST_ASSERT_EQUAL(6, tou::weekday(2000, 1, 1));    // Saturday
}

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

// Walk every day: isHoliday must agree with the Python schedule on each one.
static void test_holidays_match_python_schedule() {
    static const int kDays[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int found = 0;
    for (int y = kFirstYear; y <= kLastYear; ++y) {
        for (int m = 1; m <= 12; ++m) {
            for (int d = 1; d <= kDays[m - 1]; ++d) {
                if (m == 2 && d == 29 && !isLeap(y)) continue;
                const bool got = tou::isHoliday(y, m, d);
                char msg[32];
                snprintf(msg, sizeof msg, "%04d-%02d-%02d", y, m, d);
                TEST_ASSERT_EQUAL_MESSAGE(expectedHoliday(y, m, d), got, msg);
                found += got;
            }
        }
    }
    TEST_ASSERT_EQUAL(sizeof kExpectedHolidays / sizeof kExpectedHolidays[0], found);
}

// SDG&E moves a Sunday holiday to Monday but leaves a Saturday one in place
// (the federal rule would move it to Friday).
static void test_saturday_holiday_is_not_moved_to_friday() {
    TEST_ASSERT_FALSE(tou::isHoliday(2026, 7, 3));    // Fri; July 4 is a Saturday
    TEST_ASSERT_FALSE(tou::isHoliday(2027, 12, 24));  // Fri; Christmas is a Saturday
    TEST_ASSERT_FALSE(tou::isHoliday(2027, 12, 31));  // Fri; Jan 1 2028 is a Saturday
    TEST_ASSERT_TRUE(periodAt({2026, 7, 3, 8}) == Period::OffPeak);
}

static void test_sunday_holiday_moves_to_monday() {
    TEST_ASSERT_TRUE(tou::isHoliday(2027, 7, 5));  // Mon; July 4 is a Sunday
    TEST_ASSERT_TRUE(periodAt({2027, 7, 5, 8}) == Period::SuperOffPeak);
}

static void test_weekday_periods() {
    // Monday 2026-11-30.
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 0}) == Period::SuperOffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 5}) == Period::SuperOffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 6}) == Period::OffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 9}) == Period::OffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 10}) == Period::SuperOffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 13}) == Period::SuperOffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 14}) == Period::OffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 16}) == Period::OnPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 20}) == Period::OnPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 21}) == Period::OffPeak);
    TEST_ASSERT_TRUE(periodAt({2026, 11, 30, 23}) == Period::OffPeak);
}

static void test_weekend_and_holiday_periods() {
    // Sunday 2026-11-29 and Thanksgiving 2026-11-26: super off-peak until 2pm.
    for (int day : {29, 26}) {
        TEST_ASSERT_TRUE(periodAt({2026, 11, day, 8}) == Period::SuperOffPeak);
        TEST_ASSERT_TRUE(periodAt({2026, 11, day, 13}) == Period::SuperOffPeak);
        TEST_ASSERT_TRUE(periodAt({2026, 11, day, 14}) == Period::OffPeak);
        TEST_ASSERT_TRUE(periodAt({2026, 11, day, 17}) == Period::OnPeak);
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_weekday_known_dates);
    RUN_TEST(test_holidays_match_python_schedule);
    RUN_TEST(test_saturday_holiday_is_not_moved_to_friday);
    RUN_TEST(test_sunday_holiday_moves_to_monday);
    RUN_TEST(test_weekday_periods);
    RUN_TEST(test_weekend_and_holiday_periods);
    return UNITY_END();
}
