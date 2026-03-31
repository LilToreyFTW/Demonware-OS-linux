/* Demonware-OS Graphics System */
#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "types.h"

// Graphics modes
#define GRAPHICS_MODE_1024x768_32 0x118
#define GRAPHICS_MODE_800x600_32  0x114
#define GRAPHICS_MODE_640x480_32  0x112

// Color structure
typedef struct {
    uint8_t r, g, b, a;
} rgba_t;

// Image structure
typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t* pixels;
} image_t;

// Framebuffer info
typedef struct {
    uint32_t* address;
    uint32_t width;
    uint32_t height;
    uint32_t pitch;
    uint8_t bpp;
} framebuffer_t;

// Graphics functions
void graphics_init(uint32_t mode);
void graphics_set_pixel(uint32_t x, uint32_t y, rgba_t color);
rgba_t graphics_get_pixel(uint32_t x, uint32_t y);
void graphics_clear_screen(rgba_t color);
void graphics_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, rgba_t color);
void graphics_fill_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, rgba_t color);

// Image functions
image_t* graphics_load_bmp(const uint8_t* data);
image_t* graphics_load_jpg(const uint8_t* data);
image_t* graphics_load_image_file(const char* filename);
void graphics_draw_image(image_t* img, uint32_t x, uint32_t y);
void graphics_draw_image_scaled(image_t* img, uint32_t x, uint32_t y, uint32_t width, uint32_t height);

// Text rendering in graphics mode
void graphics_draw_text(uint32_t x, uint32_t y, const char* text, rgba_t color, uint32_t size);
void graphics_draw_text_centered(uint32_t y, const char* text, rgba_t color, uint32_t size);

// Boot screen functions
void boot_screen_show_logo();
void boot_screen_show_loading();

// Desktop functions
void desktop_init();
void desktop_draw_background();
void desktop_draw_taskbar();
void desktop_show_settings();

#endif // GRAPHICS_H
