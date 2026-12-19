// The whole artwork screen. Shared by the Kobo (main.cpp) and the Mac preview
// (preview.cpp), so that both always show the same thing.
#pragma once
#include <string>
#include "../art.h"
#include "footer.h"

// `date` and `battery` are the texts to show, or "" for nothing.
inline void draw_artwork_view(Canvas& c, const std::string& date, const std::string& battery) {
    draw_art(c);
    if (!battery.empty()) draw_battery_percentage(c, battery);
    if (!date.empty()) draw_date(c, date);
}
