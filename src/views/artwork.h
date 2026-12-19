// The whole artwork screen. Shared by the Kobo (main.cpp) and the Mac preview
// (preview.cpp), so that both always show the same thing.
#pragma once
#include <string>
#include "../art/gallery.h"
#include "footer.h"

// `date` and `battery` are the texts to show, or "" for nothing.
// Returns the name of the artwork.
inline const char* draw_artwork_view(Canvas& c, uint32_t seed, const std::string& date, const std::string& battery) {
    const char* name = draw_artwork(c, seed);
    if (!battery.empty()) draw_battery_percentage(c, battery);
    if (!date.empty()) draw_date(c, date);
    return name;
}
