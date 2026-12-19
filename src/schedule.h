// Which artwork to draw now, and when to draw the next one.
#pragma once
#include <cstdint>
#include <ctime>
#include "views/settings.h"

// The next full hour, midnight, or Monday at midnight, in local time.
inline long next_refresh(long now, Refresh refresh) {
    time_t time = now;
    tm local = *localtime(&time);
    if (refresh == Refresh::Hour) {
        // Not through mktime: one hour is ambiguous when winter time starts.
        return now + 3600 - (local.tm_min * 60 + local.tm_sec) + 2;
    }
    // Days until Monday: 7 on a Monday, 1 on a Sunday (tm_wday: Sunday = 0).
    local.tm_mday += refresh == Refresh::Day ? 1 : 7 - (local.tm_wday + 6) % 7;
    local.tm_hour = local.tm_min = local.tm_sec = 0;
    local.tm_isdst = -1;        // let mktime find out if it is summer time
    return mktime(&local) + 2;  // 2 s of margin, to be sure the date has changed
}

// The seed of the current hour, day or week: its first hour, like 2026121900.
// Drawing again in the same period, even after a restart, gives the same artwork.
inline uint32_t period_seed(long now, Refresh refresh) {
    time_t time = now;
    tm local = *localtime(&time);
    if (refresh != Refresh::Hour) local.tm_hour = 0;
    if (refresh == Refresh::Week) {
        local.tm_mday -= (local.tm_wday + 6) % 7;  // back to Monday
        local.tm_isdst = -1;
        mktime(&local);  // fixes the month and year if we crossed into the previous one
    }
    return uint32_t(local.tm_year + 1900) * 1000000 + (local.tm_mon + 1) * 10000 + local.tm_mday * 100 + local.tm_hour;
}
