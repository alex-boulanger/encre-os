// Small texts at the bottom of the screen.
#pragma once
#include <algorithm>
#include <string>
#include "../text.h"
#include "../canvas.h"

// Kept clear at the edges, so that a picture frame does not hide the text.
const int FOOTER_MARGIN = 40;

// Text on a white background: it stays readable on top of any artwork.
inline void draw_label(Canvas& c, const std::string& text, int x, int y, int size) {
    const int padding = 12;
    const int right = std::min(x + text_width(text, size) + padding, c.width);
    const int bottom = std::min(y + size + padding / 2, c.height);
    for (int py = std::max(y - padding / 2, 0); py < bottom; py++)
        for (int px = std::max(x - padding, 0); px < right; px++) c.set(px, py, 255);
    draw_text(c, text, x, y, size);
}

// Bottom right.
inline void draw_battery_percentage(Canvas& c, const std::string& text) {
    const int size = 32;
    const int x = c.width - FOOTER_MARGIN - text_width(text, size);
    const int y = c.height - FOOTER_MARGIN - size;
    draw_label(c, text, x, y, size);
}

// Bottom center.
inline void draw_date(Canvas& c, const std::string& text) {
    const int size = 48;
    const int x = (c.width - text_width(text, size)) / 2;
    const int y = c.height - FOOTER_MARGIN - size;
    draw_label(c, text, x, y, size);
}
