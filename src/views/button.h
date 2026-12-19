// A rectangle with centered text. The touch code will use the same rectangle
// to know which button is under the finger.
#pragma once
#include <algorithm>
#include <string>
#include "../canvas.h"
#include "../text.h"

struct Button {
    int x, y, width, height;
    std::string label;

    bool contains(int px, int py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }
};

// `selected` swaps the colors: white text on a black button.
inline void draw_button(Canvas& c, const Button& b, bool selected) {
    const int border = 3;
    const int size = 44;

    for (int y = b.y; y < b.y + b.height; y++)
        for (int x = b.x; x < b.x + b.width; x++) {
            // Distance to the closest edge, horizontally and vertically.
            int dx = std::min(x - b.x, b.x + b.width - 1 - x);
            int dy = std::min(y - b.y, b.y + b.height - 1 - y);
            c.set(x, y, dx < border || dy < border ? 0 : 255);
        }

    draw_text(c, b.label, b.x + (b.width - text_width(b.label, size)) / 2,
              b.y + (b.height - size) / 2, size);

    // Invert the inside only: the border stays black, so the size does not change.
    if (selected)
        for (int y = std::max(b.y + border, 0); y < std::min(b.y + b.height - border, c.height); y++)
            for (int x = std::max(b.x + border, 0); x < std::min(b.x + b.width - border, c.width); x++) {
                uint8_t& pixel = c.pixels[y * c.width + x];
                pixel = 255 - pixel;
            }
}
