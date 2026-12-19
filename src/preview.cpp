// On the Mac: writes the artwork to a PGM image instead of displaying it.
#include <cstdio>
#include "views/artwork.h"

int main(int argc, char** argv) {
    if (argc != 2) { fprintf(stderr, "usage: preview output.pgm\n"); return 1; }
    Canvas canvas(SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_artwork_view(canvas, "19/12", "100%");
    FILE* f = fopen(argv[1], "wb");
    if (!f) { perror(argv[1]); return 1; }
    fprintf(f, "P5\n%d %d\n255\n", canvas.width, canvas.height);
    fwrite(canvas.pixels.data(), 1, canvas.pixels.size(), f);
    return fclose(f) == 0 ? 0 : 1;
}
