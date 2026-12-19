// Each shape is a formula: the distance from a point to its surface, negative
// inside. All of them fit in a ball of radius 1 around the origin.
#pragma once
#include <algorithm>
#include <cmath>
#include "vec3.h"

inline float sphere(Vec3 p) { return length(p) - 1; }

inline float cube(Vec3 p) {
    const float half = 0.577f;  // 1 / sqrt(3): the corners touch the ball
    return std::max({std::abs(p.x), std::abs(p.y), std::abs(p.z)}) - half;
}

// Square base at y = -0.5, tip at y = 1.
inline float pyramid(Vec3 p) {
    const float half = 0.612f, height = 1.5f;
    const float slope = std::sqrt(height * height + half * half);
    float side = std::max(std::abs(p.x), std::abs(p.z));
    float sides = (height * side + half * (p.y - 1)) / slope;
    return std::max(sides, -0.5f - p.y);
}
