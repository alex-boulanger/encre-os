// Writes text on a canvas, with the font in assets/font.ttf. ASCII only for now.
#pragma once
#include <string>
#include "canvas.h"

// (x, y) is the top left corner of the text, `size` the line height in pixels.
void draw_text(Canvas& canvas, const std::string& text, int x, int y, int size);

// Width in pixels, to align text to the right or center it.
int text_width(const std::string& text, int size);
