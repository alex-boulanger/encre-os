// On the Mac: writes each screen to a PGM image instead of displaying it.
#include <cstdio>
#include <cstdlib>
#include <string>
#include "views/artwork.h"
#include "views/gray_chart.h"
#include "views/settings.h"

static bool save(const Canvas& canvas, const std::string& path) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) { perror(path.c_str()); return false; }
    fprintf(f, "P5\n%d %d\n255\n", canvas.width, canvas.height);
    fwrite(canvas.pixels.data(), 1, canvas.pixels.size(), f);
    return fclose(f) == 0;
}

int main(int argc, char** argv) {
    if (argc != 3) { fprintf(stderr, "usage: preview output_folder seed\n"); return 1; }
    const std::string folder = argv[1];
    const uint32_t seed = strtoul(argv[2], nullptr, 10);

    Canvas artwork(SCREEN_WIDTH, SCREEN_HEIGHT);
    const char* name = draw_artwork_view(artwork, seed, "19/12", "100%");
    printf("artwork %s, seed %u\n", name, seed);

    Canvas settings(SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_settings_view(settings, Settings{});

    Canvas chart(SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_gray_chart(chart);

    return save(artwork, folder + "/artwork.pgm") && save(settings, folder + "/settings.pgm")
        && save(chart, folder + "/grays.pgm") ? 0 : 1;
}
