#pragma once
#include "enhancements/misc_mods.hpp"
#if SHENMUE_MODS_ENABLED && SHENMUE_ENHANCEMENT_MISC_MODS_TIME
namespace shenmue::mods {
struct ClockDate { int year, month, day, hour, minute; };
enum ClockChange : unsigned { ClockMinute = 1, ClockHour = 2, ClockDay = 4, ClockMonth = 8, ClockYear = 16 };
inline unsigned PreviousClockMinute(ClockDate &date) {
    unsigned changes = ClockMinute;
    if (--date.minute >= 0)
        return changes;
    date.minute = 59;
    changes |= ClockHour;
    if (--date.hour >= 0)
        return changes;
    date.hour = 23;
    changes |= ClockDay;
    if (--date.day >= 1)
        return changes;
    changes |= ClockMonth;
    if (--date.month < 1) {
        date.month = 12;
        changes |= ClockYear;
        if (--date.year < 0)
            date.year = 99;
    }
    constexpr int days[]{0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    date.day = (date.year & 3) == 0 && date.month == 2 ? 29 : days[date.month];
    return changes;
}
}
#endif
