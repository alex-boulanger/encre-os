// Draws a 3D shape with light and shadow, by ray marching: for each pixel, a ray
// moves forward by the distance to the shape, until it touches it or misses it.
#pragma once
#include <algorithm>
#include <cmath>
#include "../canvas.h"
#include "vec3.h"

// Where a shape goes on the canvas, in pixels, and how it is turned, in radians.
struct Placement {
    float x, y, radius;
    float turn = 0;  // around the vertical axis
    float tilt = 0;  // towards the viewer: shows the top
};

// Moves a direction from the canvas to the shape's own space.
inline Vec3 to_shape(Vec3 v, const Placement& p) {
    float c = std::cos(p.tilt), s = std::sin(p.tilt);
    v = {v.x, c * v.y - s * v.z, s * v.y + c * v.z};
    c = std::cos(p.turn), s = std::sin(p.turn);
    return {c * v.x - s * v.z, v.y, s * v.x + c * v.z};
}

// `shape` is one of the formulas in shapes.h.
template <typename Shape>
void draw_shape(Canvas& canvas, const Placement& place, Shape shape) {
    const Vec3 right = to_shape({1, 0, 0}, place);
    const Vec3 up = to_shape({0, 1, 0}, place);
    const Vec3 forward = to_shape({0, 0, 1}, place);
    const Vec3 light = to_shape(normalize({-0.5f, 0.8f, -0.6f}), place);  // top left, in front

    // Brightness where the ray hits, from 0 to 1, or -1 if it misses.
    auto trace = [&](float u, float v) {
        if (u * u + v * v > 1) return -1.0f;
        const Vec3 start = right * u + up * v;
        float z = -1;
        for (int step = 0; step < 80 && z < 1; step++) {
            Vec3 p = start + forward * z;
            float distance = shape(p);
            if (distance < 0.002f) {
                // The surface faces the direction in which the distance grows fastest.
                const float e = 0.002f;
                Vec3 normal = normalize({shape(p + Vec3{e, 0, 0}) - shape(p + Vec3{-e, 0, 0}),
                                         shape(p + Vec3{0, e, 0}) - shape(p + Vec3{0, -e, 0}),
                                         shape(p + Vec3{0, 0, e}) - shape(p + Vec3{0, 0, -e})});
                return 0.08f + 0.82f * std::max(0.0f, dot(normal, light));
            }
            z += distance;
        }
        return -1.0f;
    };

    const int left = std::max(0, int(place.x - place.radius) - 1);
    const int top = std::max(0, int(place.y - place.radius) - 1);
    const int right_edge = std::min(canvas.width, int(place.x + place.radius) + 2);
    const int bottom = std::min(canvas.height, int(place.y + place.radius) + 2);
    for (int y = top; y < bottom; y++)
        for (int x = left; x < right_edge; x++) {
            // 4 rays per pixel, for smooth edges.
            const float background = canvas.pixels[y * canvas.width + x];
            float sum = 0;
            for (float dy : {0.25f, 0.75f})
                for (float dx : {0.25f, 0.75f}) {
                    float light_here = trace((x + dx - place.x) / place.radius, (place.y - y - dy) / place.radius);
                    sum += light_here < 0 ? background : light_here * 255;
                }
            canvas.set(x, y, uint8_t(sum / 4 + 0.5f));
        }
}
