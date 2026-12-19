// Chooses random places for shapes.
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "../canvas.h"
#include "random.h"
#include "render.h"

// Up to `count` big shapes that do not overlap, all cut by an edge of the screen.
inline std::vector<Placement> scatter(const Canvas& c, Random& random, int count, float min_radius, float max_radius) {
    const float gap = 12;
    std::vector<Placement> places;
    for (int attempt = 0; attempt < 400 && int(places.size()) < count; attempt++) {
        // One statement per number: the order of the draws must never change.
        Placement p{};
        p.radius = random.between(min_radius, max_radius);
        p.x = random.between(0, c.width);
        p.y = random.between(0, c.height);
        p.turn = random.between(0, 6.2832f);
        p.tilt = random.between(0.35f, 0.8f);

        // Half a radius: even the flat side of a cube goes past the edge.
        const float to_edge = std::min({p.x, c.width - p.x, p.y, c.height - p.y});
        bool good = to_edge < p.radius / 2;
        for (const Placement& other : places)
            if (std::hypot(p.x - other.x, p.y - other.y) < p.radius + other.radius + gap) good = false;
        if (good) places.push_back(p);
    }
    return places;
}
