// Every artwork, and the choice of the one to show.
// To add one: write it in works/, include it here, and add a line to GALLERY.
#pragma once
#include <cstdint>
#include "../canvas.h"
#include "dither.h"
#include "random.h"
#include "works/cubes.h"
#include "works/pyramids.h"
#include "works/spheres.h"

struct Artwork {
    const char* name;
    void (*draw)(Canvas&, Random&);  // draws on a white canvas
    int grays;  // dithering: 2 = black and white, up to 16
    int dot;    // dithering: size of a dot in pixels
};

const Artwork GALLERY[] = {
    {"spheres", draw_spheres, 2, 3},
    {"cubes", draw_cubes, 2, 3},
    {"pyramids", draw_pyramids, 2, 3},
};

// The seed decides everything: which artwork, then every random number in it.
// Returns the name of the artwork.
inline const char* draw_artwork(Canvas& c, uint32_t seed) {
    Random random(seed);
    const int count = sizeof GALLERY / sizeof GALLERY[0];
    const Artwork& artwork = GALLERY[random.integer(0, count - 1)];
    artwork.draw(c, random);
    dither(c, artwork.grays, artwork.dot);
    return artwork.name;
}
