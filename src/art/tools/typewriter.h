// An old typewriter: each key hits a bit off, with more or less ink. Hitting
// several letters at the same place makes it darker. Plain ASCII only.
#pragma once
#include <string>
#include <vector>
#include "../../canvas.h"
#include "../../text.h"
#include "../random.h"
#include "draw.h"

class Typewriter {
public:
    const int letter_width;

    explicit Typewriter(int size) : letter_width(text_width("M", size, Font::Typewriter)) {
        for (char letter = FIRST; letter <= LAST; letter++) {
            Canvas stamp(letter_width + 2 * MARGIN, size + 2 * MARGIN);
            draw_text(stamp, std::string(1, letter), MARGIN, MARGIN, size, Font::Typewriter);
            stamps.push_back(stamp);
        }
    }

    // (x, y) is the top left corner of the letter.
    void hit(Canvas& c, Random& random, char letter, float x, float y) const {
        const float shift_x = random.between(-1, 1);
        const float shift_y = random.between(-1.6f, 1.6f);
        const float ink = random.between(0.62f, 1);
        if (letter < FIRST || letter > LAST) return;
        const Canvas& stamp = stamps[letter - FIRST];
        const int left = int(std::floor(x + shift_x)) - MARGIN, top = int(std::floor(y + shift_y)) - MARGIN;
        for (int row = 0; row < stamp.height; row++)
            for (int col = 0; col < stamp.width; col++)
                paint(c, left + col, top + row, ink * (255 - stamp.pixels[row * stamp.width + col]) / 255);
    }

private:
    static const char FIRST = '!', LAST = '~';
    static const int MARGIN = 4;
    std::vector<Canvas> stamps;
};
