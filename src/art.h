// The artwork. This is where the fun happens.
#pragma once
#include <algorithm>
#include <cmath>
#include "canvas.h"

inline void draw_art(Canvas& c) {
    const float cx = c.width / 2.0f, cy = c.height / 2.0f;
    const float radius = c.width * 0.33f;

    for (int y = 0; y < c.height; y++) {
        for (int x = 0; x < c.width; x++) {
            float distance = std::hypot(x + 0.5f - cx, y + 0.5f - cy);
            // 1 = inside the circle, 0 = outside, in between = smooth edge.
            float ink = std::clamp(radius - distance + 0.5f, 0.0f, 1.0f);
            c.set(x, y, uint8_t(255 * (1 - ink)));
        }
    }

    // Small square, bottom right: orientation marker, future spot for the date.
    for (int y = c.height - 60; y < c.height - 40; y++)
        for (int x = c.width - 60; x < c.width - 40; x++) c.set(x, y, 0);
}
