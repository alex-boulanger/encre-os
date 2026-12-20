// A map typed on a typewriter: the higher the ground, the darker the letters.
#pragma once
#include "../tools/noise.h"
#include "../tools/typewriter.h"

inline void draw_density(Canvas& c, Random& random) {
    const Typewriter typewriter(27);
    const Noise noise(random);
    const float zoom = random.between(0.6f, 1.5f);
    const float ground = random.between(0.35f, 0.58f);  // how dark it is on average
    const std::string ramp = "  .,:-=+oxOX#M@";         // from light to dark

    const int line = 21, margin = 45;
    for (int row = 0; margin + (row + 1) * line < c.height - 120; row++)
        for (int col = 0; margin + (col + 1) * typewriter.letter_width < c.width - margin; col++) {
            const float height = noise.detailed(col * 0.055f * zoom, row * 0.075f * zoom, 4);
            const float dark = std::clamp(height * 1.5f + ground, 0.0f, 1.0f);
            const float x = margin + col * typewriter.letter_width, y = margin + row * line;
            typewriter.hit(c, random, ramp[int(dark * (ramp.size() - 1))], x, y);
            if (dark > 0.72f) typewriter.hit(c, random, 'H', x, y);
            if (dark > 0.86f) typewriter.hit(c, random, 'W', x, y);
        }
}
