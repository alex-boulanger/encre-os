// Small texts at the bottom of the screen.
#pragma once
#include <string>
#include "../text.h"
#include "../canvas.h"

// Kept clear at the edges, so that a picture frame does not hide the text.
const int FOOTER_MARGIN = 40;

// Bottom right.
inline void draw_battery_percentage(Canvas& c, const std::string& text) {
    const int size = 32;
    const int x = c.width - FOOTER_MARGIN - text_width(text, size);
    const int y = c.height - FOOTER_MARGIN - size;
    draw_text(c, text, x, y, size);
}

// Bottom center.
inline void draw_date(Canvas& c, const std::string& text) {
    const int size = 48;
    const int x = (c.width - text_width(text, size)) / 2;
    const int y = c.height - FOOTER_MARGIN - size;
    draw_text(c, text, x, y, size);
}
