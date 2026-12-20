#pragma once
#include "../dither.h"
#include "../layout.h"
#include "../shapes.h"

inline void draw_spheres(Canvas& c, Random& random) {
    const int count = random.integer(3, 6);
    for (const Placement& place : scatter(c, random, count, 180, 420)) draw_shape(c, place, sphere);
    dither(c, 2, 3);
}
