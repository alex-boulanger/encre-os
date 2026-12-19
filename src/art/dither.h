// Draws grays with a visible pattern of dots: ordered dithering, Bayer 8x8.
#pragma once
#include <algorithm>
#include "../canvas.h"

// The Bayer matrix: the numbers 0 to 63, each one as far as possible from its
// neighbours. The bits of x ^ y and y, interleaved, give it without a table.
inline int bayer8(int x, int y) {
    int value = 0;
    for (int bit = 0; bit < 3; bit++) {
        int a = ((x ^ y) >> bit) & 1, b = (y >> bit) & 1;
        value = value << 2 | a << 1 | b;
    }
    return value;
}

// `levels`: how many grays, from 2 (black and white only) to 16 (all the screen has).
// `dot`: size of a dot in pixels. The bigger, the more visible the pattern.
inline void dither(Canvas& c, int levels, int dot) {
    for (int top = 0; top < c.height; top += dot)
        for (int left = 0; left < c.width; left += dot) {
            const int bottom = std::min(top + dot, c.height), right = std::min(left + dot, c.width);

            // Average gray of the square that becomes one dot.
            int sum = 0;
            for (int y = top; y < bottom; y++)
                for (int x = left; x < right; x++) sum += c.pixels[y * c.width + x];
            const float gray = float(sum) / ((bottom - top) * (right - left));

            // The matrix decides whether to round up or down at this place.
            const float threshold = (bayer8(left / dot % 8, top / dot % 8) + 0.5f) / 64;
            const int level = std::min(int(gray * (levels - 1) / 255 + threshold), levels - 1);
            const uint8_t ink = uint8_t(level * 255 / (levels - 1));
            for (int y = top; y < bottom; y++)
                for (int x = left; x < right; x++) c.set(x, y, ink);
        }
}
