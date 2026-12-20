// A black slab, a striped disc caught on its edge, two lines. And a lot of white.
#pragma once
#include "../tools/draw.h"

inline void draw_tension(Canvas& c, Random& random) {
    // The slab: from a thin blade to a large square.
    const float angle = random.between(-0.45f, 0.45f);
    const float half_width = random.between(55, 235);
    const float half_height = random.between(130, 350);
    const Point slab = {c.width * random.between(0.25f, 0.75f), c.height * random.between(0.25f, 0.55f)};
    const float cosine = std::cos(angle), sine = std::sin(angle);
    fill(c, 0, 0, c.width, c.height, [&](float x, float y) {
        x -= slab.x;
        y -= slab.y;
        return std::min(half_width - std::abs(x * cosine + y * sine), half_height - std::abs(y * cosine - x * sine));
    });

    // The disc: anywhere on the edge of the slab, as long as it is well in view.
    Point disc = slab;
    for (int attempt = 0; attempt < 50; attempt++) {
        const bool on_side = random.unit() < 0.5f;
        const float end = random.unit() < 0.5f ? -1 : 1;
        const float along = random.between(-1, 1);
        const float x = half_width * (on_side ? end : along), y = half_height * (on_side ? along : end);
        disc = {slab.x + x * cosine - y * sine, slab.y + x * sine + y * cosine};
        if (disc.x > 70 && disc.x < c.width - 70 && disc.y > 70 && disc.y < c.height - 200) break;
    }
    const float small_or_big = random.unit();
    const float radius = 45 + 205 * small_or_big * small_or_big;
    const float spacing = random.between(8, 14);
    fill_circle(c, disc, radius, 255);
    fill(c, disc.x - radius, disc.y - radius, disc.x + radius, disc.y + radius, [&](float x, float y) {
        return std::min(radius - std::hypot(x - disc.x, y - disc.y), stripes(y - disc.y, spacing, spacing * 0.35f));
    });

    // The lines: one through the disc, one almost upright that answers it.
    auto long_line = [&](Point through, float direction, float thickness) {
        const float dx = 2000 * std::cos(direction), dy = 2000 * std::sin(direction);
        draw_line(c, {through.x - dx, through.y - dy}, {through.x + dx, through.y + dy}, thickness);
    };
    const float slope = random.between(0.12f, 0.75f) * (random.unit() < 0.5f ? -1 : 1);
    long_line({disc.x, disc.y + radius * random.between(-0.9f, 0.9f)}, slope, 3);
    const float opposite = disc.x < c.width / 2.0f ? random.between(0.62f, 0.94f) : random.between(0.06f, 0.38f);
    long_line({c.width * opposite, c.height / 2.0f}, PI / 2 + random.between(-0.12f, 0.12f), 2);
}
