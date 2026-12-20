// Every artwork, and the choice of the one to show.
//
// To add yours: copy a small file of works/, like arcs.h, change the name of the
// function, then include it and add a line to GALLERY. Look at it with:
//     make preview ART=yours SEED=42
//     make gallery
// Take every random choice from `random`, never from elsewhere: the same seed
// must always give the same image.
#pragma once
#include <cstdint>
#include <string>
#include "../canvas.h"
#include "random.h"
#include "works/arcs.h"
#include "works/density.h"
#include "works/loops.h"
#include "works/metal.h"
#include "works/tension.h"

struct Artwork {
    const char* name;
    void (*draw)(Canvas&, Random&);  // draws on a white canvas
};

const Artwork GALLERY[] = {
    {"arcs", draw_arcs},
    {"density", draw_density},
    {"loops", draw_loops},
    {"metal", draw_metal},
    {"tension", draw_tension},
};
const int GALLERY_SIZE = sizeof GALLERY / sizeof GALLERY[0];

// The seed decides everything: which artwork, then every random number in it.
// `only` forces one artwork by name, for the previews. Returns the name of the
// artwork, or nullptr if there is none with that name.
inline const char* draw_artwork(Canvas& c, uint32_t seed, const std::string& only = "") {
    Random random(seed);
    const Artwork* artwork = &GALLERY[random.integer(0, GALLERY_SIZE - 1)];
    if (!only.empty()) {
        artwork = nullptr;
        for (const Artwork& candidate : GALLERY)
            if (only == candidate.name) artwork = &candidate;
        if (!artwork) return nullptr;
    }
    artwork->draw(c, random);
    return artwork->name;
}
