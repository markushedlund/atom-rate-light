#include "tou.h"

#include <initializer_list>

namespace tou {

namespace {

constexpr int kSunday = 0;
constexpr int kMonday = 1;
constexpr int kThursday = 4;
constexpr int kSaturday = 6;

bool isLeap(int year) { return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0; }

int daysInMonth(int year, int month) {
    static const int kDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return month == 2 && isLeap(year) ? 29 : kDays[month - 1];
}

// The nth (1-based) given weekday of a month, or the last one when n == -1.
int nthWeekday(int year, int month, int wday, int n) {
    if (n == -1) {
        const int last = daysInMonth(year, month);
        return last - (weekday(year, month, last) - wday + 7) % 7;
    }
    const int first = 1 + (wday - weekday(year, month, 1) + 7) % 7;
    return first + 7 * (n - 1);
}

struct Date {
    int year;
    int month;
    int day;
};

Date addDays(Date d, int delta) {
    d.day += delta;
    if (d.day < 1) {
        if (--d.month < 1) {
            d.month = 12;
            --d.year;
        }
        d.day += daysInMonth(d.year, d.month);
    } else if (d.day > daysInMonth(d.year, d.month)) {
        d.day -= daysInMonth(d.year, d.month);
        if (++d.month > 12) {
            d.month = 1;
            ++d.year;
        }
    }
    return d;
}

// A fixed-date holiday moves to Friday when it falls on a Saturday and to
// Monday when it falls on a Sunday (as python-holidays' observed=True does).
Date observed(Date d) {
    const int wd = weekday(d.year, d.month, d.day);
    if (wd == kSaturday) return addDays(d, -1);
    if (wd == kSunday) return addDays(d, 1);
    return d;
}

bool sameDate(Date a, Date b) { return a.year == b.year && a.month == b.month && a.day == b.day; }

bool isFixedHoliday(Date d) {
    static const int kFixed[][2] = {{1, 1}, {7, 4}, {11, 11}, {12, 25}};
    for (const auto& md : kFixed) {
        // Next year's New Year's Day can be observed on this year's Dec 31.
        for (int year : {d.year, d.year + 1}) {
            const Date actual{year, md[0], md[1]};
            if (sameDate(actual, d) || sameDate(observed(actual), d)) return true;
        }
    }
    return false;
}

bool isFloatingHoliday(Date d) {
    struct Rule {
        int month;
        int wday;
        int n;
    };
    static const Rule kRules[] = {
        {2, kMonday, 3},     // Presidents' Day
        {5, kMonday, -1},    // Memorial Day
        {9, kMonday, 1},     // Labor Day
        {11, kThursday, 4},  // Thanksgiving
    };
    for (const auto& r : kRules) {
        if (d.month == r.month && d.day == nthWeekday(d.year, r.month, r.wday, r.n)) return true;
    }
    return false;
}

}  // namespace

int weekday(int year, int month, int day) {
    // Sakamoto's algorithm.
    static const int kOffsets[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (month < 3) --year;
    return (year + year / 4 - year / 100 + year / 400 + kOffsets[month - 1] + day) % 7;
}

bool isHoliday(int year, int month, int day) {
    const Date d{year, month, day};
    return isFixedHoliday(d) || isFloatingHoliday(d);
}

Period periodAt(const LocalTime& t) {
    if (t.hour >= 16 && t.hour < 21) return Period::OnPeak;
    if (t.hour < 6) return Period::SuperOffPeak;
    const int wd = weekday(t.year, t.month, t.day);
    const bool dayOff = wd == kSaturday || wd == kSunday || isHoliday(t.year, t.month, t.day);
    const int superStart = dayOff ? 6 : 10;
    if (t.hour >= superStart && t.hour < 14) return Period::SuperOffPeak;
    return Period::OffPeak;
}

}  // namespace tou
