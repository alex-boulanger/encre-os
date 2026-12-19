// The settings screen, shown when encre-os starts.
#pragma once
#include <string>
#include "button.h"

enum class Refresh { Hour, Day, Week };

struct Settings {
    bool show_date = true;
    Refresh refresh = Refresh::Day;
};

// Every button of the screen, in one place: drawing and touch both read it.
// All rows go from x = 100 to x = 658, with 18 px between buttons.
const Button DATE_ON_BUTTON  = {100, 310, 270, 100, "on"};
const Button DATE_OFF_BUTTON = {388, 310, 270, 100, "off"};

const Button HOUR_BUTTON = {100, 520, 174, 100, "hour"};
const Button DAY_BUTTON  = {292, 520, 174, 100, "day"};
const Button WEEK_BUTTON = {484, 520, 174, 100, "week"};

const Button START_BUTTON = {100, 740, 558, 140, "start"};

inline void draw_settings_view(Canvas& c, const Settings& settings) {
    const std::string title = "encre-os";
    const int title_size = 72;
    draw_text(c, title, (c.width - text_width(title, title_size)) / 2, 100, title_size);

    draw_text(c, "Date", 100, 260, 36);
    draw_button(c, DATE_ON_BUTTON, settings.show_date);
    draw_button(c, DATE_OFF_BUTTON, !settings.show_date);

    draw_text(c, "Refresh", 100, 470, 36);
    draw_button(c, HOUR_BUTTON, settings.refresh == Refresh::Hour);
    draw_button(c, DAY_BUTTON, settings.refresh == Refresh::Day);
    draw_button(c, WEEK_BUTTON, settings.refresh == Refresh::Week);

    draw_button(c, START_BUTTON, true);
}

// Applies a tap to the settings. Returns false if it changes nothing.
inline bool tap_settings(Settings& settings, int x, int y) {
    const Settings before = settings;
    if (DATE_ON_BUTTON.contains(x, y)) settings.show_date = true;
    if (DATE_OFF_BUTTON.contains(x, y)) settings.show_date = false;
    if (HOUR_BUTTON.contains(x, y)) settings.refresh = Refresh::Hour;
    if (DAY_BUTTON.contains(x, y)) settings.refresh = Refresh::Day;
    if (WEEK_BUTTON.contains(x, y)) settings.refresh = Refresh::Week;
    return settings.show_date != before.show_date || settings.refresh != before.refresh;
}
