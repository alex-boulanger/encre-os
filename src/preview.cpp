// On the Mac: writes each screen to a PGM image instead of displaying it.
#include <cstdio>
#include <cstdlib>
#include <string>
#include "views/artwork.h"
#include "views/settings.h"

static bool save(const Canvas& canvas, const std::string& path) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) { perror(path.c_str()); return false; }
    fprintf(f, "P5\n%d %d\n255\n", canvas.width, canvas.height);
    fwrite(canvas.pixels.data(), 1, canvas.pixels.size(), f);
    return fclose(f) == 0;
}

// One column per artwork, one line per seed: shows if each one varies enough.
static Canvas contact_sheet(uint32_t seed) {
    const int seeds = 5, shrink = 3, gap = 12, title = 44;
    const int width = SCREEN_WIDTH / shrink, height = SCREEN_HEIGHT / shrink;
    Canvas sheet(GALLERY_SIZE * (width + gap) + gap, title + seeds * (height + gap));
    for (auto& pixel : sheet.pixels) pixel = 170;
    for (int col = 0; col < GALLERY_SIZE; col++) {
        const int left = gap + col * (width + gap);
        draw_text(sheet, GALLERY[col].name, left, 6, 32);
        for (int row = 0; row < seeds; row++) {
            Canvas artwork(SCREEN_WIDTH, SCREEN_HEIGHT);
            draw_artwork(artwork, seed + row * 100, GALLERY[col].name);
            for (int y = 0; y < height; y++)
                for (int x = 0; x < width; x++) {
                    int sum = 0;
                    for (int i = 0; i < shrink * shrink; i++)
                        sum += artwork.pixels[(y * shrink + i / shrink) * SCREEN_WIDTH + x * shrink + i % shrink];
                    sheet.set(left + x, title + row * (height + gap) + y, uint8_t(sum / (shrink * shrink)));
                }
        }
    }
    return sheet;
}

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: preview output_folder seed [artwork | gallery]\n"); return 1; }
    const std::string folder = argv[1];
    const uint32_t seed = strtoul(argv[2], nullptr, 10);

    const std::string only = argc > 3 ? argv[3] : "";
    if (only == "gallery") return save(contact_sheet(seed), folder + "/gallery.pgm") ? 0 : 1;

    // Every artwork with this seed, or only the one asked for.
    bool found = false;
    for (const Artwork& a : GALLERY) {
        if (!only.empty() && only != a.name) continue;
        found = true;
        Canvas artwork(SCREEN_WIDTH, SCREEN_HEIGHT);
        draw_artwork_view(artwork, seed, "19/12", "100%", a.name);
        if (!save(artwork, folder + "/artworks/" + a.name + ".pgm")) return 1;
    }
    if (!found) {
        fprintf(stderr, "no artwork \"%s\", there are:", only.c_str());
        for (const Artwork& a : GALLERY) fprintf(stderr, " %s", a.name);
        fprintf(stderr, "\n");
        return 1;
    }
    Canvas chosen(SCREEN_WIDTH, SCREEN_HEIGHT);
    printf("with seed %u, the Kobo shows: %s\n", seed, draw_artwork(chosen, seed));

    Canvas settings(SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_settings_view(settings, Settings{});
    return save(settings, folder + "/settings.pgm") ? 0 : 1;
}
