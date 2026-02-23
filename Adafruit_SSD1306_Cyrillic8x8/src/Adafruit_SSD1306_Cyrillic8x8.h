#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>

#ifdef __cplusplus
extern "C" {
#endif

// Draw a UTF-8 string using an 8x8 font (column-major, SSD1306-friendly).
// Works with any Adafruit_GFX display (including Adafruit_SSD1306).
//
// Coordinates are pixel coordinates (x, y).
// Newline '\n' moves to next 8-pixel row (y += 8) and resets x to x0.
// Carriage return '\r' resets x to x0.
// If wrap=true: when x+8 exceeds display width, it goes to next line.
//
// color: 1 draws pixels, 0 clears pixels.

void gfx8x8_draw_utf8(Adafruit_GFX &gfx,
                      int16_t x0,
                      int16_t y0,
                      const char *utf8,
                      bool wrap,
                      uint16_t color);

// Draw a single Unicode BMP codepoint (U+0000..U+FFFF) at (x,y).
// Returns true if glyph exists, false if fallback '?' used.
bool gfx8x8_draw_codepoint(Adafruit_GFX &gfx,
                           int16_t x,
                           int16_t y,
                           uint16_t codepoint,
                           uint16_t color);

#ifdef __cplusplus
}
#endif
