// SDG&E EV-TOU-5 pricing periods, computed from local (Pacific) time.
// Rates as published on sdge.com (Nov 2026).
//   Super off-peak: every day 12am-6am; weekdays also 10am-2pm (all year since
//                   SDG&E dropped the March/April-only rule); weekends and
//                   SDG&E holidays 12am-2pm.
//   On-peak:        every day 4pm-9pm.
//   Off-peak:       the rest.
#pragma once

namespace tou {

enum class Period { SuperOffPeak, OffPeak, OnPeak };

struct LocalTime {
    int year;
    int month;  // 1-12
    int day;    // 1-31
    int hour;   // 0-23
};

// 0 = Sunday ... 6 = Saturday.
int weekday(int year, int month, int day);

// One of SDG&E's 8 holidays (or its observed weekday).
bool isHoliday(int year, int month, int day);

Period periodAt(const LocalTime& t);

}  // namespace tou
