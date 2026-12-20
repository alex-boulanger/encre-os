// Smooth randomness (Perlin style): two close points get close values. It gives
// hills, waves and flows, where Random gives dust.
#pragma once
#include <cmath>
#include <cstdint>
#include "../random.h"

class Noise {
public:
    explicit Noise(Random& random) : seed(uint32_t(random.integer(0, 1 << 30))) {}

    // About -1 to 1. Changes over a distance of 1: multiply x and y by a small
    // number, like 0.003 per pixel, to get large shapes.
    float at(float x, float y) const {
        const int left = int(std::floor(x)), top = int(std::floor(y));
        const float u = ease(x - left), v = ease(y - top);
        const float above = mix(corner(left, top), corner(left + 1, top), u);
        const float below = mix(corner(left, top + 1), corner(left + 1, top + 1), u);
        return mix(above, below, v) * 2 - 1;
    }

    // Same, with finer and finer details added on top. `layers`: 1 = round, 5 = rocky.
    float detailed(float x, float y, int layers) const {
        float total = 0, strength = 0.5f;
        for (int i = 0; i < layers; i++) {
            total += strength * at(x, y);
            x = x * 2 + 17.3f;
            y = y * 2 + 9.1f;
            strength /= 2;
        }
        return total;
    }

private:
    uint32_t seed;

    static float ease(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }
    static float mix(float a, float b, float t) { return a + (b - a) * t; }

    // A fixed random value, from 0 to 1, for each point with whole coordinates.
    float corner(int x, int y) const {
        uint32_t n = uint32_t(x) * 374761393u + uint32_t(y) * 668265263u + seed * 2246822519u;
        n = (n ^ (n >> 13)) * 1274126177u;
        n = (n ^ (n >> 16)) * 2654435761u;
        return float((n ^ (n >> 15)) & 0xFFFFFF) / float(0xFFFFFF);
    }
};
