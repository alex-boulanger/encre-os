// The 16 grays of the screen, in bands folded like liquid metal.
#pragma once
#include "../../canvas.h"
#include "../tools/noise.h"

inline void draw_metal(Canvas& c, Random& random) {
    const Noise noise(random);
    const float zoom = random.between(0.0011f, 0.0024f);
    const float fold = random.between(1.5f, 4);
    const float bands = random.between(26, 60);

    for (int y = 0; y < c.height; y++)
        for (int x = 0; x < c.width; x++) {
            // The noise decides where to read the noise: that makes the folds.
            const float u = x * zoom, v = y * zoom;
            const float height = noise.detailed(u + fold * noise.detailed(u, v, 3), v + 4, 3);
            const int gray = int((height + 1) * bands) % 16;
            c.set(x, y, uint8_t(gray * 17));
        }
}
