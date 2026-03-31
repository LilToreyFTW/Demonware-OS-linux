/* Demonware-OS Font Rendering System */
#ifndef FONT_H
#define FONT_H

#include "types.h"
#include "graphics.h"

// Font structure
typedef struct {
    uint8_t width;        // Character width
    uint8_t height;       // Character height
    uint8_t* data;        // Font bitmap data
    uint8_t first_char;   // First ASCII character
    uint8_t char_count;   // Number of characters
    uint8_t spacing;      // Character spacing
} font_t;

// Simple 8x8 font data (ASCII 32-126)
extern const uint8_t font_8x8_data[95][8];

// Font functions
font_t* font_load_8x8(void);
font_t* font_load_custom(const uint8_t* data, uint8_t width, uint8_t height, uint8_t first_char, uint8_t char_count);
void font_free(font_t* font);

// Text rendering functions
void font_draw_char(font_t* font, uint32_t x, uint32_t y, char c, rgba_t color);
void font_draw_string(font_t* font, uint32_t x, uint32_t y, const char* text, rgba_t color);
uint32_t font_get_string_width(font_t* font, const char* text);
uint32_t font_get_char_width(font_t* font);
uint32_t font_get_height(font_t* font);

// Built-in fonts
extern font_t* default_font;

#endif // FONT_H
