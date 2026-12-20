// Pens and brushes. Everything has smooth edges, and may go off the canvas.
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "../../canvas.h"

const float PI = 3.14159265f;

struct Point { float x, y; };

// Covers a pixel with a gray. `amount`: 0 = not at all, 1 = completely.
inline void paint(Canvas& c, int x, int y, float amount, int gray = 0) {
    if (x < 0 || y < 0 || x >= c.width || y >= c.height || amount <= 0) return;
    uint8_t& pixel = c.pixels[y * c.width + x];
    pixel = uint8_t(pixel + (gray - pixel) * std::min(amount, 1.0f) + 0.5f);
}

// Fills any shape inside a box. `inside(x, y)` tells how many pixels deep a point
// is in the shape, negative outside: for a circle, radius - distance to the center.
// Combine shapes with std::min (both) and std::max (either).
template <typename Inside>
void fill(Canvas& c, float left, float top, float right, float bottom, Inside inside, int gray = 0) {
    const int x1 = int(std::min(float(c.width), right + 1)), y1 = int(std::min(float(c.height), bottom + 1));
    for (int y = int(std::max(0.0f, top - 1)); y < y1; y++)
        for (int x = int(std::max(0.0f, left - 1)); x < x1; x++)
            paint(c, x, y, inside(float(x), float(y)) + 0.5f, gray);
}

inline void fill_circle(Canvas& c, Point center, float radius, int gray = 0) {
    fill(c, center.x - radius, center.y - radius, center.x + radius, center.y + radius,
         [=](float x, float y) { return radius - std::hypot(x - center.x, y - center.y); }, gray);
}

// Parallel stripes, to use as `inside`: `position` is measured across the stripes.
inline float stripes(float position, float spacing, float thickness) {
    const float middle = spacing / 2;
    return thickness / 2 - std::abs(position - std::floor(position / spacing) * spacing - middle);
}

inline void draw_line(Canvas& c, Point a, Point b, float thickness, int gray = 0) {
    const float dx = b.x - a.x, dy = b.y - a.y, length2 = dx * dx + dy * dy + 1e-6f, half = thickness / 2;
    const int y1 = std::min(c.height - 1, int(std::max(a.y, b.y) + half + 1));
    for (int y = std::max(0, int(std::min(a.y, b.y) - half - 1)); y <= y1; y++) {
        // Only look at the pixels near the line: much faster for long slanted ones.
        float from = std::min(a.x, b.x), to = std::max(a.x, b.x);
        if (std::abs(dy) > 1) {
            const float margin = (half + 2) * (1 + std::abs(dx / dy)), middle = a.x + (y - a.y) * dx / dy;
            from = std::max(from, middle - margin);
            to = std::min(to, middle + margin);
        }
        const int x1 = int(std::min(float(c.width - 1), to + half + 1));
        for (int x = int(std::max(0.0f, from - half - 1)); x <= x1; x++) {
            const float t = std::clamp(((x - a.x) * dx + (y - a.y) * dy) / length2, 0.0f, 1.0f);
            const float ink = half + 0.5f - std::hypot(x - a.x - t * dx, y - a.y - t * dy);
            if (ink <= 0) continue;
            // Darkest wins: no darker dots where two pieces of a path meet.
            uint8_t& pixel = c.pixels[y * c.width + x];
            const uint8_t wanted = uint8_t(255 + (gray - 255) * std::min(ink, 1.0f));
            pixel = std::min(pixel, wanted);
        }
    }
}

// A pen that never leaves the paper.
inline void draw_path(Canvas& c, const std::vector<Point>& points, float thickness, int gray = 0) {
    for (size_t i = 1; i < points.size(); i++) draw_line(c, points[i - 1], points[i], thickness, gray);
}
