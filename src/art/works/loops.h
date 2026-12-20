// Rings like those of a tree, more and more bent by the noise.
#pragma once
#include "../tools/draw.h"
#include "../tools/noise.h"

inline void draw_loops(Canvas& c, Random& random) {
    const Noise noise(random);
    const Point center = {c.width * random.between(0.35f, 0.65f), c.height * random.between(0.35f, 0.6f)};
    const float spacing = random.between(6.5f, 11);
    const float bend = random.between(0.7f, 1.4f);
    const int bold = random.integer(6, 12);  // one thick ring out of...

    const int rings = int(c.height * 0.48f / spacing);
    for (int ring = 0; ring < rings; ring++) {
        const float radius = 6 + ring * spacing, progress = float(ring) / rings;
        std::vector<Point> path;
        for (int i = 0; i <= 420; i++) {
            const float angle = 2 * PI * i / 420, x = std::cos(angle), y = std::sin(angle);
            const float r = radius * (1 + progress * bend * noise.detailed(x * 1.1f + 5, y * 1.1f + ring * 0.028f, 3));
            path.push_back({center.x + r * x, center.y + r * y});
        }
        draw_path(c, path, ring % bold == bold / 2 ? 4.5f : 1.6f);
    }
}
