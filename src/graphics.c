/* Demonware-OS Graphics Implementation */
#include "graphics.h"
#include "font.h"

// Forward declarations for freestanding environment
void* malloc(size_t size);
void free(void* ptr);

// Global framebuffer
static framebuffer_t fb;

// Initialize font system
static uint8_t font_initialized = 0;

// VBE BIOS call structure
typedef struct {
    uint16_t attributes;
    uint8_t  winA,winB;
    uint16_t granularity;
    uint16_t winsize;
    uint16_t segmentA, segmentB;
    uint32_t realFctPtr;
    uint16_t pitch;
    uint16_t Xres, Yres;
    uint8_t  Wchar, Ychar, planes, bpp, banks;
    uint8_t  memory_model, bank_size, image_pages;
    uint8_t  reserved0;
    uint8_t  red_mask, red_position;
    uint8_t  green_mask, green_position;
    uint8_t  blue_mask, blue_position;
    uint8_t  rsv_mask, rsv_position;
    uint8_t  directcolor_info;
    uint32_t physbase;
    uint32_t reserved1;
    uint16_t reserved2;
} __attribute__((packed)) vbe_mode_info_t;

void graphics_init(uint32_t mode) {
    // In a real implementation, this would:
    // 1. Call VBE BIOS interrupt to set graphics mode
    // 2. Get framebuffer information
    // 3. Initialize graphics state

    // For now, we'll simulate with a known resolution
    fb.width = 1024;
    fb.height = 768;
    fb.bpp = 32;
    fb.pitch = fb.width * (fb.bpp / 8);

    // In real implementation, this would be the actual framebuffer address
    fb.address = (uint32_t*)0xE0000000; // Example framebuffer address
}

void graphics_set_pixel(uint32_t x, uint32_t y, rgba_t color) {
    if (x >= fb.width || y >= fb.height) return;

    uint32_t pixel = (color.a << 24) | (color.r << 16) | (color.g << 8) | color.b;
    fb.address[y * fb.width + x] = pixel;
}

rgba_t graphics_get_pixel(uint32_t x, uint32_t y) {
    if (x >= fb.width || y >= fb.height) return (rgba_t){0, 0, 0, 0};

    uint32_t pixel = fb.address[y * fb.width + x];
    return (rgba_t){
        .r = (pixel >> 16) & 0xFF,
        .g = (pixel >> 8) & 0xFF,
        .b = pixel & 0xFF,
        .a = (pixel >> 24) & 0xFF
    };
}

void graphics_clear_screen(rgba_t color) {
    for (uint32_t y = 0; y < fb.height; y++) {
        for (uint32_t x = 0; x < fb.width; x++) {
            graphics_set_pixel(x, y, color);
        }
    }
}

void graphics_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, rgba_t color) {
    // Top edge
    for (uint32_t i = 0; i < width; i++) {
        graphics_set_pixel(x + i, y, color);
        graphics_set_pixel(x + i, y + height - 1, color);
    }

    // Left and right edges
    for (uint32_t i = 0; i < height; i++) {
        graphics_set_pixel(x, y + i, color);
        graphics_set_pixel(x + width - 1, y + i, color);
    }
}

void graphics_fill_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, rgba_t color) {
    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            graphics_set_pixel(x + i, y + j, color);
        }
    }
}

// Simple BMP loader (24-bit uncompressed)
image_t* graphics_load_bmp(const uint8_t* data) {
    // Check BMP signature
    if (data[0] != 'B' || data[1] != 'M') {
        return NULL;
    }

    // Extract info from header
    uint32_t width = *(uint32_t*)(data + 18);
    uint32_t height = *(uint32_t*)(data + 22);
    uint32_t data_offset = *(uint32_t*)(data + 10);

    // Allocate image structure
    image_t* img = (image_t*)malloc(sizeof(image_t));
    if (!img) return NULL;

    img->width = width;
    img->height = height;
    img->pixels = (uint32_t*)malloc(width * height * sizeof(uint32_t));
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    // Convert BGR to RGB
    const uint8_t* pixel_data = data + data_offset;
    for (uint32_t y = 0; y < height; y++) {
        for (uint32_t x = 0; x < width; x++) {
            uint32_t src_index = ((height - 1 - y) * width + x) * 3;
            uint32_t dst_index = y * width + x;

            uint8_t b = pixel_data[src_index];
            uint8_t g = pixel_data[src_index + 1];
            uint8_t r = pixel_data[src_index + 2];

            img->pixels[dst_index] = (0xFF << 24) | (r << 16) | (g << 8) | b;
        }
    }

    return img;
}

// Simple JPG loader (basic implementation)
image_t* graphics_load_jpg(const uint8_t* data) {
    // Check JPG signature (SOI marker)
    if (data[0] != 0xFF || data[1] != 0xD8) {
        return NULL;
    }

    // For now, create a placeholder image
    // In a real implementation, this would parse the JPG structure
    image_t* img = (image_t*)malloc(sizeof(image_t));
    if (!img) return NULL;

    img->width = 640;  // Default size
    img->height = 480;
    img->pixels = (uint32_t*)malloc(img->width * img->height * sizeof(uint32_t));
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    // Fill with a gradient pattern as placeholder
    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width; x++) {
            uint8_t r = (x * 255) / img->width;
            uint8_t g = (y * 255) / img->height;
            uint8_t b = 128;
            img->pixels[y * img->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
        }
    }

    return img;
}

// Load image from file system
image_t* graphics_load_image_file(const char* filename) {
    // TODO: Implement actual file system loading
    // For now, create placeholder based on filename

    image_t* img = (image_t*)malloc(sizeof(image_t));
    if (!img) return NULL;

    // Determine size based on image type
    if (strstr(filename, "background.jpg") || strstr(filename, "desktop.jpg")) {
        img->width = 1024;
        img->height = 768;
    } else if (strstr(filename, "os.jpg") || strstr(filename, "settings.jpg")) {
        img->width = 256;
        img->height = 256;
    } else {
        img->width = 640;
        img->height = 480;
    }

    img->pixels = (uint32_t*)malloc(img->width * img->height * sizeof(uint32_t));
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    // Create appropriate pattern based on filename
    if (strstr(filename, "background.jpg")) {
        // Boot background - professional gradient
        for (uint32_t y = 0; y < img->height; y++) {
            for (uint32_t x = 0; x < img->width; x++) {
                uint8_t r = 15 + (x * 25) / img->width;
                uint8_t g = 15 + (y * 20) / img->height;
                uint8_t b = 35 + ((x + y) * 15) / (img->width + img->height);
                if ((x + y) % 50 < 25) {
                    r += 10; g += 10; b += 15;
                }
                img->pixels[y * img->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
            }
        }
    } else if (strstr(filename, "desktop.jpg")) {
        // Desktop wallpaper - demon theme
        for (uint32_t y = 0; y < img->height; y++) {
            for (uint32_t x = 0; x < img->width; x++) {
                uint8_t r = 20 + (x * 35) / img->width;
                uint8_t g = 0;
                uint8_t b = 0 + (y * 20) / img->height;
                img->pixels[y * img->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
            }
        }
    } else if (strstr(filename, "os.jpg")) {
        // OS logo - circular pattern
        for (uint32_t y = 0; y < img->height; y++) {
            for (uint32_t x = 0; x < img->width; x++) {
                uint32_t cx = img->width / 2;
                uint32_t cy = img->height / 2;
                uint32_t dx = x - cx;
                uint32_t dy = y - cy;
                uint32_t dist = dx * dx + dy * dy;

                if (dist < 10000) {
                    uint8_t intensity = 255 - (dist * 255) / 10000;
                    img->pixels[y * img->width + x] = (255 << 24) | (intensity << 16) | (0 << 8) | (intensity / 2);
                } else {
                    img->pixels[y * img->width + x] = (255 << 24) | (0 << 16) | (0 << 8) | (0);
                }
            }
        }
    } else if (strstr(filename, "settings.jpg")) {
        // Settings background - professional blue-gray
        for (uint32_t y = 0; y < img->height; y++) {
            for (uint32_t x = 0; x < img->width; x++) {
                uint8_t r = 45 + (x * 20) / img->width;
                uint8_t g = 45 + (y * 15) / img->height;
                uint8_t b = 55 + (x * 25) / img->width;
                img->pixels[y * img->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
            }
        }
    } else {
        // Default gradient
        for (uint32_t y = 0; y < img->height; y++) {
            for (uint32_t x = 0; x < img->width; x++) {
                uint8_t r = (x * 255) / img->width;
                uint8_t g = (y * 255) / img->height;
                uint8_t b = 128;
                img->pixels[y * img->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
            }
        }
    }

    return img;
}

void graphics_draw_image(image_t* img, uint32_t x, uint32_t y) {
    if (!img) return;

    for (uint32_t j = 0; j < img->height; j++) {
        for (uint32_t i = 0; i < img->width; i++) {
            if (x + i < fb.width && y + j < fb.height) {
                uint32_t pixel = img->pixels[j * img->width + i];
                rgba_t color = {
                    .r = (pixel >> 16) & 0xFF,
                    .g = (pixel >> 8) & 0xFF,
                    .b = pixel & 0xFF,
                    .a = (pixel >> 24) & 0xFF
                };
                graphics_set_pixel(x + i, y + j, color);
            }
        }
    }
}

void graphics_draw_image_scaled(image_t* img, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    if (!img) return;

    float x_ratio = (float)img->width / width;
    float y_ratio = (float)img->height / height;

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            uint32_t src_x = (uint32_t)(i * x_ratio);
            uint32_t src_y = (uint32_t)(j * y_ratio);

            if (src_x < img->width && src_y < img->height) {
                uint32_t pixel = img->pixels[src_y * img->width + src_x];
                rgba_t color = {
                    .r = (pixel >> 16) & 0xFF,
                    .g = (pixel >> 8) & 0xFF,
                    .b = pixel & 0xFF,
                    .a = (pixel >> 24) & 0xFF
                };
                graphics_set_pixel(x + i, y + j, color);
            }
        }
    }
}

// Simple font rendering (using built-in font)
void graphics_draw_text(uint32_t x, uint32_t y, const char* text, rgba_t color, uint32_t size) {
    // Initialize font if not already done
    if (!font_initialized) {
        default_font = font_load_8x8();
        font_initialized = 1;
    }

    if (!default_font || !text) return;

    // Adjust size (simple scaling)
    uint32_t scale = (size > 0) ? (size / 8) : 1;
    if (scale < 1) scale = 1;

    font_draw_string(default_font, x, y, text, color);
}

void graphics_draw_text_centered(uint32_t y, const char* text, rgba_t color, uint32_t size) {
    // Initialize font if not already done
    if (!font_initialized) {
        default_font = font_load_8x8();
        font_initialized = 1;
    }

    if (!default_font || !text) return;

    uint32_t text_width = font_get_string_width(default_font, text);
    uint32_t x = (1024 - text_width) / 2; // Center horizontally

    font_draw_string(default_font, x, y, text, color);
}

// Boot screen functions
void boot_screen_show_logo() {
    // Clear screen with black background
    graphics_clear_screen((rgba_t){0, 0, 0, 255});

    // Load and display background.jpg as main boot screen
    // TODO: Load actual assets/background.jpg file from disk
    // For now, create a placeholder representing your background.jpg
    image_t* boot_bg = (image_t*)malloc(sizeof(image_t));
    if (boot_bg) {
        boot_bg->width = 1024;
        boot_bg->height = 768;
        boot_bg->pixels = (uint32_t*)malloc(boot_bg->width * boot_bg->height * sizeof(uint32_t));

        if (boot_bg->pixels) {
            // Create a boot background pattern (representing your background.jpg)
            for (uint32_t y = 0; y < boot_bg->height; y++) {
                for (uint32_t x = 0; x < boot_bg->width; x++) {
                    // Professional boot background - elegant gradient
                    uint8_t r = 15 + (x * 25) / boot_bg->width;
                    uint8_t g = 15 + (y * 20) / boot_bg->height;
                    uint8_t b = 35 + ((x + y) * 15) / (boot_bg->width + boot_bg->height);

                    // Add some subtle pattern for depth
                    if ((x + y) % 50 < 25) {
                        r += 10;
                        g += 10;
                        b += 15;
                    }

                    boot_bg->pixels[y * boot_bg->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
                }
            }

            // Draw the background image filling entire screen
            graphics_draw_image(boot_bg, 0, 0);

            free(boot_bg->pixels);
        }
        free(boot_bg);
    }

    // Add boot overlay text on top of background.jpg
    // Create semi-transparent overlay for text readability
    for (uint32_t y = 300; y < 500; y++) {
        for (uint32_t x = 200; x < 824; x++) {
            rgba_t current = graphics_get_pixel(x, y);
            rgba_t overlay = {0, 0, 0, 180}; // Semi-transparent black
            rgba_t blended = {
                .r = (current.r * (255 - overlay.a) + overlay.r * overlay.a) / 255,
                .g = (current.g * (255 - overlay.a) + overlay.g * overlay.a) / 255,
                .b = (current.b * (255 - overlay.a) + overlay.b * overlay.a) / 255,
                .a = 255
            };
            graphics_set_pixel(x, y, blended);
        }
    }

    // Display "Demonware-OS" text on top of background
    graphics_draw_text_centered(350, "Demonware-OS", (rgba_t){255, 255, 255, 255}, 32);
    graphics_draw_text_centered(390, "Professional Operating System", (rgba_t){200, 200, 200, 255}, 18);
    graphics_draw_text_centered(420, "Starting up...", (rgba_t){150, 150, 170, 255}, 14);
}

void boot_screen_show_loading() {
    // Show loading animation on top of background.jpg
    // Add progress bar overlay
    uint32_t bar_width = 400;
    uint32_t bar_height = 20;
    uint32_t bar_x = (1024 - bar_width) / 2;
    uint32_t bar_y = 460;

    // Draw progress bar background
    graphics_fill_rect(bar_x, bar_y, bar_width, bar_height, (rgba_t){40, 40, 50, 255});

    // Draw progress bar fill (simulated progress)
    uint32_t progress = 60; // 60% progress
    graphics_fill_rect(bar_x, bar_y, (bar_width * progress) / 100, bar_height, (rgba_t){180, 0, 0, 255});

    // Draw progress bar border
    graphics_draw_rect(bar_x, bar_y, bar_width, bar_height, (rgba_t){100, 100, 120, 255});

    // Show loading text
    graphics_draw_text_centered(440, "Booting kernel...", (rgba_t){200, 200, 220, 255}, 16);
    graphics_draw_text_centered(460, "Initializing system services...", (rgba_t){150, 150, 170, 255}, 14);
}
