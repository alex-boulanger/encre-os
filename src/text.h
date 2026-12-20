// Writes text on a canvas, with the fonts in assets/. ASCII only for now.
#pragma once
#include <string>
#include "canvas.h"

enum class Font { Interface, Typewriter };

// (x, y) is the top left corner of the text, `size` the line height in pixels.
void draw_text(Canvas& canvas, const std::string& text, int x, int y, int size, Font font = Font::Interface);

// Width in pixels, to align text to the right or center it.
int text_width(const std::string& text, int size, Font font = Font::Interface);
