// A grayscale canvas: 0 = black, 255 = white.
// Knows nothing about the Kobo, so it also works on the Mac.
#pragma once
#include <cstdint>
#include <vector>

// Visible screen size of the Kobo Aura Edition 2.
// In memory each line is 768 pixels wide: the last 10 are invisible padding.
constexpr int SCREEN_WIDTH = 758;
constexpr int SCREEN_HEIGHT = 1024;

struct Canvas {
    int width, height;
    std::vector<uint8_t> pixels;

    Canvas(int w, int h) : width(w), height(h), pixels(w * h, 255) {}

    void set(int x, int y, uint8_t gray) {
        if (x >= 0 && x < width && y >= 0 && y < height) pixels[y * width + x] = gray;
    }
};
