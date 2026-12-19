// A test card, to judge the grays of the real screen.
#pragma once
#include <string>
#include "../art/dither.h"
#include "../canvas.h"
#include "../text.h"

// From black to white, with the given dithering.
inline void draw_gradient(Canvas& c, int x0, int y0, int width, int height, int levels, int dot) {
    Canvas strip(width, height);
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) strip.set(x, y, uint8_t(x * 255 / (width - 1)));
    dither(strip, levels, dot);
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) c.set(x0 + x, y0 + y, strip.pixels[y * width + x]);
}

inline void draw_gray_chart(Canvas& c) {
    const int left = 43, cell = 42, width = 16 * cell, height = 110;

    draw_text(c, "16 grays", left, 24, 28);
    for (int i = 0; i < 16; i++)
        for (int y = 56; y < 56 + height; y++)
            for (int x = 0; x < cell; x++) c.set(left + i * cell + x, y, uint8_t(i * 17));

    struct Row { int levels, dot; };
    int y = 184;
    for (Row row : {Row{2, 1}, Row{2, 2}, Row{2, 3}, Row{2, 4}, Row{4, 3}}) {
        draw_text(c, "Bayer, " + std::to_string(row.levels) + " grays, dot " + std::to_string(row.dot), left, y, 28);
        draw_gradient(c, left, y + 32, width, height, row.levels, row.dot);
        y += 160;
    }
}
