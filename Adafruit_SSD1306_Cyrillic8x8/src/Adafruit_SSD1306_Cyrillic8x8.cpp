#include "Adafruit_SSD1306_Cyrillic8x8.h"

#include <string.h>

#include "font8x8_basic_tr.h"
#include "font8x8_cyrillic_tr.h"

// ---------------- UTF-8 -> Unicode (BMP) ----------------
static uint16_t utf8_decode_1(const char **pp, const char *end) {
  const unsigned char *p = (const unsigned char *)(*pp);
  if (p >= (const unsigned char *)end) return 0;

  unsigned char c0 = p[0];

  // 1-byte (ASCII)
  if (c0 < 0x80) {
    (*pp) += 1;
    return (uint16_t)c0;
  }

  // 2-byte
  if ((c0 & 0xE0) == 0xC0) {
    if ((p + 1) >= (const unsigned char *)end) {
      (*pp) += 1;
      return (uint16_t)'?';
    }
    unsigned char c1 = p[1];
    if ((c1 & 0xC0) != 0x80) {
      (*pp) += 1;
      return (uint16_t)'?';
    }
    uint16_t cp = (uint16_t)(((c0 & 0x1F) << 6) | (c1 & 0x3F));
    (*pp) += 2;
    return cp;
  }

  // 3-byte
  if ((c0 & 0xF0) == 0xE0) {
    if ((p + 2) >= (const unsigned char *)end) {
      (*pp) += 1;
      return (uint16_t)'?';
    }
    unsigned char c1 = p[1];
    unsigned char c2 = p[2];
    if (((c1 & 0xC0) != 0x80) || ((c2 & 0xC0) != 0x80)) {
      (*pp) += 1;
      return (uint16_t)'?';
    }
    uint16_t cp = (uint16_t)(((c0 & 0x0F) << 12) | ((c1 & 0x3F) << 6) | (c2 & 0x3F));
    (*pp) += 3;
    return cp;
  }

  // 4-byte and other sequences are not supported here
  (*pp) += 1;
  return (uint16_t)'?';
}

// Font is stored as 8 bytes, each byte is a COLUMN (x), each bit is a ROW (y).
static void draw_glyph_columns(Adafruit_GFX &gfx, int16_t x, int16_t y, const uint8_t *cols, uint16_t color) {
  for (int cx = 0; cx < 8; cx++) {
    uint8_t col = cols[cx];
    for (int ry = 0; ry < 8; ry++) {
      if (col & (1u << ry)) {
        gfx.drawPixel(x + cx, y + ry, color);
      }
    }
  }
}

static const uint8_t *glyph_from_codepoint(uint16_t cp, bool *is_fallback) {
  if (is_fallback) *is_fallback = false;

  // ASCII
  if (cp < 0x80) return font8x8_basic_tr[(uint8_t)cp];

  // Cyrillic YO/yo
  if (cp == 0x0401) return font8x8_cyrillic_YO_upper;
  if (cp == 0x0451) return font8x8_cyrillic_yo_lower;

  // Cyrillic uppercase А..Я
  if (cp >= 0x0410 && cp <= 0x042F) return font8x8_cyrillic_upper[cp - 0x0410];

  // Cyrillic lowercase а..я
  if (cp >= 0x0430 && cp <= 0x044F) return font8x8_cyrillic_lower[cp - 0x0430];

  // Fallback
  if (is_fallback) *is_fallback = true;
  return font8x8_basic_tr[(uint8_t)'?'];
}

bool gfx8x8_draw_codepoint(Adafruit_GFX &gfx, int16_t x, int16_t y, uint16_t codepoint, uint16_t color) {
  bool fb = false;
  const uint8_t *g = glyph_from_codepoint(codepoint, &fb);
  draw_glyph_columns(gfx, x, y, g, color);
  return !fb;
}

void gfx8x8_draw_utf8(Adafruit_GFX &gfx,
                      int16_t x0,
                      int16_t y0,
                      const char *utf8,
                      bool wrap,
                      uint16_t color) {
  if (!utf8) return;

  int16_t x = x0;
  int16_t y = y0;

  const char *p = utf8;
  const char *end = utf8 + strlen(utf8);

  int16_t w = gfx.width();
  int16_t h = gfx.height();

  while (p < end && *p) {
    uint16_t cp = utf8_decode_1(&p, end);

    if (cp == (uint16_t)'\n') {
      x = x0;
      y += 8;
      if (y > h - 8) break;
      continue;
    }

    if (cp == (uint16_t)'\r') {
      x = x0;
      continue;
    }

    if (wrap && (x > (w - 8))) {
      x = x0;
      y += 8;
      if (y > h - 8) break;
    }

    gfx8x8_draw_codepoint(gfx, x, y, cp, color);
    x += 8;

    if (!wrap && (x > w - 8)) break;
  }
}
