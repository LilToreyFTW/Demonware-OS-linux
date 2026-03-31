/* Demonware-OS Desktop Environment */
#include "graphics.h"
#include "kernel.h"
#include "steam.h"

// Forward declarations for freestanding environment
void* malloc(size_t size);
void free(void* ptr);

// Math functions for gear drawing
double cos(double angle);
double sin(double angle);

// Function declarations
void desktop_launch_steam(void);
void desktop_draw_steam_icon(uint32_t x, uint32_t y, uint32_t width, uint32_t height);

// Desktop icons
typedef struct {
    uint32_t x, y;
    uint32_t width, height;
    const char* label;
    const char* icon_path;
    void (*on_click)(void);
} desktop_icon_t;

// Function declarations
void desktop_draw_icon(desktop_icon_t* icon);
void desktop_draw_clock(void);

// Desktop state
typedef struct {
    uint32_t wallpaper_mode;  // 0=stretch, 1=center, 2=tile, 3=fill
    uint32_t taskbar_height;
    uint8_t show_clock;
    uint8_t show_icons;
} desktop_config_t;

static desktop_config_t desktop_config = {
    .wallpaper_mode = 0,  // Stretch
    .taskbar_height = 40,
    .show_clock = 1,
    .show_icons = 1
};

// Sample desktop icons
static desktop_icon_t desktop_icons[] = {
    {50, 80, 64, 64, "Terminal", "assets/icons/terminal.bmp", NULL},
    {130, 80, 64, 64, "Settings", "GEAR_ICON", desktop_show_settings},
    {50, 160, 64, 64, "File Manager", "assets/icons/files.bmp", NULL},
    {130, 160, 64, 64, "Steam", "STEAM_ICON", desktop_launch_steam},
    {50, 240, 64, 64, "Web Browser", "assets/icons/browser.bmp", NULL},
    {130, 240, 64, 64, "Games", "assets/icons/games.bmp", NULL}
};

void desktop_init() {
    // Initialize graphics mode
    graphics_init(GRAPHICS_MODE_1024x768_32);
    
    // Draw desktop background
    desktop_draw_background();
    
    // Draw desktop icons
    if (desktop_config.show_icons) {
        for (uint32_t i = 0; i < sizeof(desktop_icons) / sizeof(desktop_icon_t); i++) {
            desktop_draw_icon(&desktop_icons[i]);
        }
    }
    
    // Draw taskbar
    desktop_draw_taskbar();
    
    // Draw clock
    if (desktop_config.show_clock) {
        desktop_draw_clock();
    }
}

void desktop_draw_background() {
    // Clear with dark background color
    graphics_clear_screen((rgba_t){10, 10, 20, 255});
    
    // Load desktop wallpaper from assets/desktop.jpg
    // TODO: Actually load the JPG file from disk
    // For now, create a placeholder that represents your desktop.jpg
    image_t* wallpaper = (image_t*)malloc(sizeof(image_t));
    if (wallpaper) {
        wallpaper->width = 1024;
        wallpaper->height = 768;
        wallpaper->pixels = (uint32_t*)malloc(wallpaper->width * wallpaper->height * sizeof(uint32_t));
        
        if (wallpaper->pixels) {
            // Create a desktop-like background pattern (representing your desktop.jpg)
            for (uint32_t y = 0; y < wallpaper->height; y++) {
                for (uint32_t x = 0; x < wallpaper->width; x++) {
                    // Demon theme - dark red gradient
                    uint8_t r = 20 + (x * 35) / wallpaper->width;
                    uint8_t g = 0;
                    uint8_t b = 0 + (y * 20) / wallpaper->height;
                    wallpaper->pixels[y * wallpaper->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
                }
            }
            
            // Draw the wallpaper
            switch (desktop_config.wallpaper_mode) {
                case 0: // Stretch
                    graphics_draw_image_scaled(wallpaper, 0, 0, 1024, 768);
                    break;
                case 1: // Center
                    graphics_draw_image(wallpaper, (1024 - wallpaper->width) / 2, (768 - wallpaper->height) / 2);
                    break;
                default:
                    graphics_draw_image_scaled(wallpaper, 0, 0, 1024, 768);
                    break;
            }
            
            free(wallpaper->pixels);
        }
        free(wallpaper);
    }
    
    // Add gradient overlay for depth
    for (uint32_t y = 0; y < 768; y++) {
        uint8_t alpha = (uint8_t)(y * 255 / 768);
        rgba_t overlay_color = {0, 0, 20, alpha / 4};
        for (uint32_t x = 0; x < 1024; x++) {
            rgba_t current = graphics_get_pixel(x, y);
            rgba_t blended = {
                .r = (current.r * (255 - overlay_color.a) + overlay_color.r * overlay_color.a) / 255,
                .g = (current.g * (255 - overlay_color.a) + overlay_color.g * overlay_color.a) / 255,
                .b = (current.b * (255 - overlay_color.a) + overlay_color.b * overlay_color.a) / 255,
                .a = 255
            };
            graphics_set_pixel(x, y, blended);
        }
    }
}

void desktop_draw_icon(desktop_icon_t* icon) {
    // Draw icon background (semi-transparent)
    rgba_t icon_bg = {40, 40, 50, 200};
    graphics_fill_rect(icon->x, icon->y, icon->width, icon->height, icon_bg);
    
    // Draw special icons based on type
    if (strcmp(icon->icon_path, "GEAR_ICON") == 0) {
        desktop_draw_gear_icon(icon->x, icon->y, icon->width, icon->height);
    } else if (strcmp(icon->icon_path, "STEAM_ICON") == 0) {
        desktop_draw_steam_icon(icon->x, icon->y, icon->width, icon->height);
    } else {
        // TODO: Draw actual icon image for other icons
        // image_t* icon_img = graphics_load_bmp(icon->icon_path);
        // if (icon_img) {
        //     graphics_draw_image(icon_img, icon->x, icon->y);
        // }
    }
    
    // Draw icon border
    rgba_t border_color = {100, 100, 120, 255};
    graphics_draw_rect(icon->x, icon->y, icon->width, icon->height, border_color);
    
    // Draw icon label
    graphics_draw_text(icon->x, icon->y + icon->height + 5, icon->label, (rgba_t){255, 255, 255, 255}, 12);
}

void desktop_draw_gear_icon(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    uint32_t center_x = x + width / 2;
    uint32_t center_y = y + height / 2;
    uint32_t outer_radius = width / 3;
    uint32_t inner_radius = width / 6;
    
    // Draw simple gear using basic shapes
    // Outer circle
    for (uint32_t r = inner_radius; r <= outer_radius; r++) {
        for (int angle = 0; angle < 360; angle += 30) {
            // Simple approximation using integer math
            int px = center_x + (r * cos_table[angle % 360]) / 1000;
            int py = center_y + (r * sin_table[angle % 360]) / 1000;
            if (px >= (int)x && px < (int)(x + width) && py >= (int)y && py < (int)(y + height)) {
                graphics_set_pixel(px, py, (rgba_t){200, 200, 220, 255});
            }
        }
    }
    
    // Draw gear teeth (8 rectangular teeth around the circle)
    for (int i = 0; i < 8; i++) {
        int angle = i * 45; // 45 degrees apart
        int tooth_x = center_x + (outer_radius * cos_table[angle % 360]) / 1000;
        int tooth_y = center_y + (outer_radius * sin_table[angle % 360]) / 1000;
        
        // Draw tooth as small rectangle
        graphics_fill_rect(tooth_x - 3, tooth_y - 6, 6, 12, (rgba_t){180, 180, 200, 255});
    }
    
    // Draw inner hole
    for (uint32_t r = 0; r < inner_radius; r++) {
        for (int angle = 0; angle < 360; angle += 30) {
            int px = center_x + (r * cos_table[angle % 360]) / 1000;
            int py = center_y + (r * sin_table[angle % 360]) / 1000;
            if (px >= (int)x && px < (int)(x + width) && py >= (int)y && py < (int)(y + height)) {
                graphics_set_pixel(px, py, (rgba_t){60, 60, 80, 255});
            }
        }
    }
    
    // Draw center cross
    graphics_fill_rect(center_x - 2, center_y - inner_radius, 4, inner_radius * 2, (rgba_t){100, 100, 120, 255});
    graphics_fill_rect(center_x - inner_radius, center_y - 2, inner_radius * 2, 4, (rgba_t){100, 100, 120, 255});
}

// Simple trigonometry lookup tables (scaled by 1000 for integer math)
static const int cos_table[360] = {
    1000, 999, 999, 998, 997, 996, 994, 992, 989, 986, 983, 979, 975, 970, 965, 959,
    953, 946, 939, 931, 923, 914, 904, 894, 883, 871, 859, 846, 833, 819, 804, 789,
    773, 757, 740, 723, 705, 687, 668, 649, 629, 609, 588, 567, 546, 524, 502, 480,
    458, 435, 412, 389, 366, 342, 319, 295, 271, 247, 223, 199, 174, 150, 126, 101,
    77, 52, 28, 3, -21, -46, -70, -94, -118, -142, -166, -189, -212, -235, -258, -280,
    -302, -324, -345, -366, -387, -407, -427, -446, -465, -483, -501, -518, -535, -551, -567, -582,
    -597, -611, -624, -637, -649, -660, -671, -681, -690, -699, -707, -714, -720, -726, -731, -735,
    -739, -742, -744, -746, -747, -747, -747, -746, -744, -742, -739, -735, -731, -726, -720, -714,
    -707, -699, -690, -681, -671, -660, -649, -637, -624, -611, -597, -582, -567, -551, -535, -518,
    -501, -483, -465, -446, -427, -407, -387, -366, -345, -324, -302, -280, -258, -235, -212, -189,
    -166, -142, -118, -94, -70, -46, -21, 3, 28, 52, 77, 101, 126, 150, 174, 199,
    223, 247, 271, 295, 319, 342, 366, 389, 412, 435, 458, 480, 502, 524, 546, 567,
    588, 609, 629, 649, 668, 687, 705, 723, 740, 757, 773, 789, 804, 819, 833, 846,
    859, 871, 883, 894, 904, 914, 923, 931, 939, 946, 953, 959, 965, 970, 975, 979,
    983, 986, 989, 992, 994, 996, 997, 998, 999, 999, 1000, 999, 999, 998, 997, 996,
    994, 992, 989, 986, 983, 979, 975, 970, 965, 959, 953, 946, 939, 931, 923, 914,
    904, 894, 883, 871, 859, 846, 833, 819, 804, 789, 773, 757, 740, 723, 705, 687,
    668, 649, 629, 609, 588, 567, 546, 524, 502, 480, 458, 435, 412, 389, 366, 342,
    319, 295, 271, 247, 223, 199, 174, 150, 126, 101, 77, 52, 28, 3, -21, -46,
    -70, -94, -118, -142, -166, -189, -212, -235, -258, -280, -302, -324, -345, -366, -387, -407,
    -427, -446, -465, -483, -501, -518, -535, -551, -567, -582, -597, -611, -624, -637, -649, -660,
    -671, -681, -690, -699, -707, -714, -720, -726, -731, -735, -739, -742, -744, -746, -747, -747,
    -747, -746, -744, -742, -739, -735, -731, -726, -720, -714, -707, -699, -690, -681, -671, -660,
    -649, -637, -624, -611, -597, -582, -567, -551, -535, -518, -501, -483, -465, -446, -427, -407,
    -387, -366, -345, -324, -302, -280, -258, -235, -212, -189, -166, -142, -118, -94, -70, -46,
    -21, 3, 28, 52, 77, 101, 126, 150, 174, 199, 223, 247, 271, 295, 319, 342,
    366, 389, 412, 435, 458, 480, 502, 524, 546, 567, 588, 609, 629, 649, 668, 687,
    705, 723, 740, 757, 773, 789, 804, 819, 833, 846, 859, 871, 883, 894, 904, 914,
    923, 931, 939, 946, 953, 959, 965, 970, 975, 979, 983, 986, 989, 992, 994, 996,
    997, 998, 999, 999
};

static const int sin_table[360] = {
    0, 17, 35, 52, 70, 87, 105, 122, 139, 156, 174, 191, 208, 225, 242, 259,
    276, 292, 309, 326, 342, 358, 375, 391, 407, 423, 438, 454, 469, 485, 500, 515,
    530, 545, 559, 574, 588, 602, 615, 629, 642, 655, 668, 681, 693, 706, 718, 730,
    742, 753, 764, 775, 786, 796, 806, 816, 825, 834, 843, 852, 860, 868, 876, 883,
    890, 896, 902, 908, 913, 918, 923, 927, 931, 935, 938, 941, 944, 946, 948, 950,
    951, 952, 953, 953, 953, 953, 952, 951, 950, 948, 946, 944, 941, 938, 935, 931,
    927, 923, 918, 913, 908, 902, 896, 890, 883, 876, 868, 860, 852, 843, 834, 825,
    816, 806, 796, 786, 775, 764, 753, 742, 730, 718, 706, 693, 681, 668, 655, 642,
    629, 615, 602, 588, 574, 559, 545, 530, 515, 500, 485, 469, 454, 438, 423, 407,
    391, 375, 358, 342, 326, 309, 292, 276, 259, 242, 225, 208, 191, 174, 156, 139,
    122, 105, 87, 70, 52, 35, 17, 0, -17, -35, -52, -70, -87, -105, -122, -139,
    -156, -174, -191, -208, -225, -242, -259, -276, -292, -309, -326, -342, -358, -375, -391, -407,
    -423, -438, -454, -469, -485, -500, -515, -530, -545, -559, -574, -588, -602, -615, -629, -642,
    -655, -668, -681, -693, -706, -718, -730, -742, -753, -764, -775, -786, -796, -806, -816, -825,
    -834, -843, -852, -860, -868, -876, -883, -890, -896, -902, -908, -913, -918, -923, -927, -931,
    -935, -938, -941, -944, -946, -948, -950, -951, -952, -953, -953, -953, -953, -952, -951, -950,
    -948, -946, -944, -941, -938, -935, -931, -927, -923, -918, -913, -908, -902, -896, -890, -883,
    -876, -868, -860, -852, -843, -834, -825, -816, -806, -796, -786, -775, -764, -753, -742, -730,
    -718, -706, -693, -681, -668, -655, -642, -629, -615, -602, -588, -574, -559, -545, -530, -515,
    -500, -485, -469, -454, -438, -423, -407, -391, -375, -358, -342, -326, -309, -292, -276, -259,
    -242, -225, -208, -191, -174, -156, -139, -122, -105, -87, -70, -52, -35, -17, 0, 17,
    35, 52, 70, 87, 105, 122, 139, 156, 174, 191, 208, 225, 242, 259, 276, 292,
    309, 326, 342, 358, 375, 391, 407, 423, 438, 454, 469, 485, 500, 515, 530, 545,
    559, 574, 588, 602, 615, 629, 642, 655, 668, 681, 693, 706, 718, 730, 742, 753,
    764, 775, 786, 796, 806, 816, 825, 834, 843, 852, 860, 868, 876, 883, 890, 896,
    902, 908, 913, 918, 923, 927, 931, 935, 938, 941, 944, 946, 948, 950, 951, 952,
    953, 953, 953, 953, 952, 951, 950, 948, 946, 944, 941, 938, 935, 931, 927, 923,
    918, 913, 908, 902, 896, 890, 883, 876, 868, 860, 852, 843, 834, 825, 816, 806,
    796, 786, 775, 764, 753, 742, 730, 718, 706, 693, 681, 668, 655, 642, 629, 615,
    602, 588, 574, 559, 545, 530, 515, 500, 485, 469, 454, 438, 423, 407, 391, 375,
    358, 342, 326, 309, 292, 276, 259, 242, 225, 208, 191, 174, 156, 139, 122, 105,
    87, 70, 52, 35, 17, 0, -17, -35, -52, -70, -87, -105, -122, -139, -156, -174,
    -191, -208, -225, -242, -259, -276, -292, -309, -326, -342, -358, -375, -391, -407, -423, -438,
    -454, -469, -485, -500, -515, -530, -545, -559, -574, -588, -602, -615, -629, -642, -655, -668,
    -681, -693, -706, -718, -730, -742, -753, -764, -775, -786, -796, -806, -816, -825, -834, -843,
    -852, -860, -868, -876, -883, -890, -896, -902, -908, -913, -918, -923, -927, -931, -935, -938,
    -941, -944, -946, -948, -950, -951, -952, -953, -953, -953, -953, -952, -951, -950, -948, -946,
    -944, -941, -938, -935, -931, -927, -923, -918, -913, -908, -902, -896, -890, -883, -876, -868,
    -860, -852, -843, -834, -825, -816, -806, -796, -786, -775, -764, -753, -742, -730, -718, -706,
    -693, -681, -668, -655, -642, -629, -615, -602, -588, -574, -559, -545, -530, -515, -500, -485,
    -469, -454, -438, -423, -407, -391, -375, -358, -342, -326, -309, -292, -276, -259, -242, -225,
    -208, -191, -174, -156, -139, -122, -105, -87, -70, -52, -35, -17
};

// Steam icon drawing function
void desktop_draw_steam_icon(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    uint32_t center_x = x + width / 2;
    uint32_t center_y = y + height / 2;
    
    // Draw Steam logo (simplified version)
    // Outer circle background
    for (uint32_t r = 0; r <= width / 2; r++) {
        for (int angle = 0; angle < 360; angle += 30) {
            int px = center_x + (r * cos_table[angle % 360]) / 1000;
            int py = center_y + (r * sin_table[angle % 360]) / 1000;
            if (px >= (int)x && px < (int)(x + width) && py >= (int)y && py < (int)(y + height)) {
                graphics_set_pixel(px, py, (rgba_t){30, 100, 180, 255}); // Steam blue
            }
        }
    }
    
    // Inner Steam symbol (simplified)
    graphics_fill_rect(center_x - 12, center_y - 8, 24, 16, (rgba_t){255, 255, 255, 255});
    graphics_fill_rect(center_x - 8, center_y - 12, 16, 24, (rgba_t){255, 255, 255, 255});
    
    // Add some detail to make it look like Steam logo
    graphics_fill_rect(center_x - 4, center_y - 4, 8, 8, (rgba_t){30, 100, 180, 255});
    
    // Add highlight effect
    graphics_fill_rect(center_x - 2, center_y - 10, 4, 4, (rgba_t){100, 150, 220, 255});
}

// Launch Steam function
void desktop_launch_steam(void) {
    // Initialize Steam if not already running
    if (!steam_is_running()) {
        steam_init();
    }
    
    // Login with default user if not logged in
    if (!steam_is_online()) {
        steam_login("DemonwareUser", "password123");
        steam_connect();
    }
    
    // Open Steam client
    // In real implementation, would launch Steam main window
    // For now, just show a message
    graphics_clear_screen((rgba_t){20, 30, 50, 255});
    graphics_draw_text_centered(384, "Steam Client", (rgba_t){255, 255, 255, 255}, 24);
    graphics_draw_text_centered(420, "Welcome to Steam", (rgba_t){30, 100, 180, 255}, 18);
    graphics_draw_text_centered(450, "Library, Store, and Community", (rgba_t){200, 200, 220, 255}, 14);
    graphics_draw_text_centered(480, "Press ESC to return to desktop", (rgba_t){150, 150, 170, 255}, 12);
}

void desktop_draw_taskbar() {
    // Draw taskbar background
    rgba_t taskbar_color = {30, 30, 40, 255};
    graphics_fill_rect(0, 768 - desktop_config.taskbar_height, 1024, desktop_config.taskbar_height, taskbar_color);
    
    // Draw taskbar border
    rgba_t border_color = {80, 80, 100, 255};
    graphics_draw_rect(0, 768 - desktop_config.taskbar_height, 1024, desktop_config.taskbar_height, border_color);
    
    // Draw Start button
    rgba_t start_color = {150, 0, 0, 255}; // Red demon theme
    graphics_fill_rect(5, 768 - desktop_config.taskbar_height + 5, 80, 30, start_color);
    graphics_draw_text(15, 768 - desktop_config.taskbar_height + 12, "Demon", (rgba_t){255, 255, 255, 255}, 14);
    
    // Draw quick launch icons
    for (uint32_t i = 0; i < 3; i++) {
        graphics_fill_rect(100 + i * 35, 768 - desktop_config.taskbar_height + 8, 24, 24, (rgba_t){60, 60, 70, 255});
        graphics_draw_rect(100 + i * 35, 768 - desktop_config.taskbar_height + 8, 24, 24, (rgba_t){100, 100, 120, 255});
    }
}

void desktop_draw_clock() {
    // TODO: Get actual system time
    const char* time_str = "00:00:00";
    
    // Calculate text position (right-aligned)
    graphics_draw_text(1024 - 80, 768 - desktop_config.taskbar_height + 12, time_str, (rgba_t){255, 255, 255, 255}, 14);
}

void desktop_show_settings() {
    // Enhanced settings window with tabs
    uint32_t window_width = 700;
    uint32_t window_height = 500;
    uint32_t window_x = (1024 - window_width) / 2;
    uint32_t window_y = (768 - window_height) / 2;
    
    // Load and display actual settings.jpg as background
    // TODO: Load actual assets/settings.jpg file from disk
    // For now, create a placeholder representing your settings.jpg
    image_t* settings_bg = (image_t*)malloc(sizeof(image_t));
    if (settings_bg) {
        settings_bg->width = window_width - 20;
        settings_bg->height = window_height - 80;
        settings_bg->pixels = (uint32_t*)malloc(settings_bg->width * settings_bg->height * sizeof(uint32_t));
        
        if (settings_bg->pixels) {
            // Create a settings-like background pattern (representing your settings.jpg)
            for (uint32_t y = 0; y < settings_bg->height; y++) {
                for (uint32_t x = 0; x < settings_bg->width; x++) {
                    // Settings theme - professional blue-gray gradient
                    uint8_t r = 45 + (x * 20) / settings_bg->width;
                    uint8_t g = 45 + (y * 15) / settings_bg->height;
                    uint8_t b = 55 + (x * 25) / settings_bg->width;
                    settings_bg->pixels[y * settings_bg->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
                }
            }
            
            // Draw the settings background
            graphics_draw_image(settings_bg, window_x + 10, window_y + 70);
            
            free(settings_bg->pixels);
        }
        free(settings_bg);
    }
    
    // Window border with glow effect
    for (int i = 3; i >= 0; i--) {
        uint8_t alpha = 255 - i * 50;
        rgba_t glow_color = {150, 150, 170, alpha};
        graphics_draw_rect(window_x - i, window_y - i, window_width + i*2, window_height + i*2, glow_color);
    }
    
    // Title bar
    rgba_t title_color = {80, 0, 0, 255}; // Dark red demon theme
    graphics_fill_rect(window_x, window_y, window_width, 35, title_color);
    graphics_draw_text_centered(window_y + 22, "⚙ Demonware-OS System Settings", (rgba_t){255, 255, 255, 255}, 16);
    
    // Tab bar
    const char* tabs[] = {"General", "Display", "Network", "Security", "Advanced"};
    uint32_t tab_width = window_width / 5;
    
    for (uint32_t i = 0; i < 5; i++) {
        rgba_t tab_color = (i == 0) ? (rgba_t){100, 0, 0, 255} : (rgba_t){50, 50, 60, 255};
        graphics_fill_rect(window_x + i * tab_width, window_y + 35, tab_width, 25, tab_color);
        graphics_draw_text(window_x + i * tab_width + 10, window_y + 42, tabs[i], (rgba_t){255, 255, 255, 255}, 12);
    }
    
    // Settings options with icons
    struct {
        const char* label;
        const char* value;
        uint32_t y_offset;
    } settings_items[] = {
        {"Desktop Background", "assets/background.jpg", 20},
        {"Theme Color", "Demon Red", 50},
        {"Screen Resolution", "1024x768", 80},
        {"Taskbar Position", "Bottom", 110},
        {"Network Status", "Connected", 140},
        {"User Account", "root@demonware", 170},
        {"System Uptime", "2h 34m", 200},
        {"Memory Usage", "45%", 230},
        {"CPU Usage", "12%", 260},
        {"Firewall Status", "Active", 290}
    };
    
    for (uint32_t i = 0; i < sizeof(settings_items) / sizeof(settings_items[0]); i++) {
        uint32_t y_pos = window_y + 70 + settings_items[i].y_offset;
        
        // Draw setting icon
        graphics_fill_rect(window_x + 20, y_pos + 2, 16, 16, (rgba_t){150, 0, 0, 255});
        
        // Draw setting label
        graphics_draw_text(window_x + 45, y_pos, settings_items[i].label, (rgba_t){200, 200, 220, 255}, 13);
        
        // Draw setting value
        graphics_draw_text(window_x + 250, y_pos, settings_items[i].value, (rgba_t){150, 150, 170, 255}, 13);
        
        // Draw edit button
        graphics_draw_rect(window_x + window_width - 80, y_pos, 60, 20, (rgba_t){100, 100, 120, 255});
        graphics_draw_text(window_x + window_width - 75, y_pos + 3, "Edit", (rgba_t){255, 255, 255, 255}, 11);
    }
    
    // Bottom buttons
    graphics_fill_rect(window_x + window_width - 180, window_y + window_height - 35, 80, 25, (rgba_t){150, 0, 0, 255});
    graphics_draw_text(window_x + window_width - 165, window_y + window_height - 28, "Apply", (rgba_t){255, 255, 255, 255}, 12);
    
    graphics_fill_rect(window_x + window_width - 90, window_y + window_height - 35, 80, 25, (rgba_t){60, 60, 70, 255});
    graphics_draw_text(window_x + window_width - 75, window_y + window_height - 28, "Cancel", (rgba_t){255, 255, 255, 255}, 12);
}
