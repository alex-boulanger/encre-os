// Tiles: quarter circles and stripes that meet by chance.
#pragma once
#include "../tools/draw.h"

inline void draw_arcs(Canvas& c, Random& random) {
    const int columns = random.integer(2, 4);
    const float size = float(c.width) / columns;
    const float start = -size * random.between(0, 0.6f);

    for (float top = start; top < c.height; top += size)
        for (int col = 0; col < columns; col++) {
            const float left = col * size;
            const Point corner = {left + random.integer(0, 1) * size, top + random.integer(0, 1) * size};
            const int kind = random.integer(0, 4);  // 4 = left empty
            fill(c, left, top, left + size, top + size, [&](float x, float y) {
                const float tile = std::min({x - left, left + size - x, y - top, top + size - y});
                const float distance = std::hypot(x - corner.x, y - corner.y);
                if (kind == 0) return std::min(tile, size - distance);
                if (kind == 1) return std::min({tile, size - distance, stripes(distance, 13, 5.2f)});
                if (kind == 2) return std::min(tile, distance - size);
                if (kind == 3) return std::min(tile, stripes(y - top, 13, 3.2f));
                return -1.0f;
            });
        }
}
