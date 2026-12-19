// When to draw the next artwork.
#pragma once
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
