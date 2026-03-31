/* Demonware-OS GUI Desktop Environment Implementation */
#include "gui.h"
#include "kernel.h"
#include "graphics.h"
#include "fs.h"
#include <string.h>

// Global GUI state
static gui_state_t gui_state;

// Simple 8x16 font data (ASCII characters 32-127)
static const uint8_t font_data[95][16] = {
    // Space (32)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ! (33)
    {0x00, 0x00, 0x18, 0x3C, 0x3C, 0x3C, 0x18, 0x18, 0x18, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00},
    // " (34)
    {0x00, 0x66, 0x66, 0x66, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // # (35)
    {0x00, 0x00, 0x00, 0x6C, 0x6C, 0xFE, 0x6C, 0x6C, 0x6C, 0xFE, 0x6C, 0x6C, 0x00, 0x00, 0x00, 0x00},
    // $ (36)
    {0x00, 0x10, 0x10, 0x7C, 0xD6, 0xD0, 0xD0, 0x7C, 0x16, 0x16, 0x7C, 0x10, 0x10, 0x00, 0x00, 0x00},
    // % (37)
    {0x00, 0x00, 0x00, 0x00, 0xC6, 0xC6, 0x0C, 0x18, 0x30, 0x60, 0xC6, 0xC6, 0x00, 0x00, 0x00, 0x00},
    // & (38)
    {0x00, 0x00, 0x38, 0x6C, 0x6C, 0x38, 0x76, 0xDC, 0xCC, 0xCC, 0xCC, 0x76, 0x00, 0x00, 0x00, 0x00},
    // ' (39)
    {0x00, 0x30, 0x30, 0x30, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ( (40)
    {0x00, 0x00, 0x0C, 0x18, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x18, 0x0C, 0x00, 0x00, 0x00, 0x00},
    // ) (41)
    {0x00, 0x00, 0x30, 0x18, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x18, 0x30, 0x00, 0x00, 0x00, 0x00},
    // * (42)
    {0x00, 0x00, 0x00, 0x00, 0x66, 0x3C, 0xFF, 0x3C, 0x66, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // + (43)
    {0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x7E, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // , (44)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x18, 0x30, 0x00, 0x00, 0x00},
    // - (45)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // . (46)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00},
    // / (47)
    {0x00, 0x00, 0x00, 0x00, 0x06, 0x0C, 0x18, 0x30, 0x60, 0xC0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00},
    // 0 (48)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0xCE, 0xDE, 0xF6, 0xE6, 0xC6, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // 1 (49)
    {0x00, 0x00, 0x18, 0x38, 0x78, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x7E, 0x00, 0x00, 0x00, 0x00},
    // 2 (50)
    {0x00, 0x00, 0x7C, 0xC6, 0x06, 0x0C, 0x18, 0x30, 0x60, 0xC0, 0xC6, 0xFE, 0x00, 0x00, 0x00, 0x00},
    // 3 (51)
    {0x00, 0x00, 0x7C, 0xC6, 0x06, 0x06, 0x3C, 0x06, 0x06, 0x06, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // 4 (52)
    {0x00, 0x00, 0x0C, 0x1C, 0x3C, 0x6C, 0xCC, 0xFE, 0x0C, 0x0C, 0x0C, 0x1E, 0x00, 0x00, 0x00, 0x00},
    // 5 (53)
    {0x00, 0x00, 0xFE, 0xC0, 0xC0, 0xC0, 0xFC, 0x06, 0x06, 0x06, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // 6 (54)
    {0x00, 0x00, 0x38, 0x60, 0xC0, 0xC0, 0xFC, 0xC6, 0xC6, 0xC6, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // 7 (55)
    {0x00, 0x00, 0xFE, 0xC6, 0x06, 0x06, 0x0C, 0x18, 0x30, 0x30, 0x30, 0x30, 0x00, 0x00, 0x00, 0x00},
    // 8 (56)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0xC6, 0x7C, 0xC6, 0xC6, 0xC6, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // 9 (57)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0xC6, 0x7E, 0x06, 0x06, 0x0C, 0x18, 0x70, 0x00, 0x00, 0x00, 0x00},
    // : (58)
    {0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ; (59)
    {0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x18, 0x18, 0x30, 0x00, 0x00, 0x00, 0x00},
    // < (60)
    {0x00, 0x00, 0x00, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x30, 0x18, 0x0C, 0x06, 0x00, 0x00, 0x00, 0x00},
    // = (61)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // > (62)
    {0x00, 0x00, 0x00, 0x60, 0x30, 0x18, 0x0C, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x00, 0x00, 0x00, 0x00},
    // ? (63)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0x0C, 0x18, 0x18, 0x18, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00},
    // @ (64)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0xC6, 0xDE, 0xDE, 0xDE, 0xDC, 0xC0, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // A (65)
    {0x00, 0x00, 0x10, 0x38, 0x6C, 0xC6, 0xC6, 0xFE, 0xC6, 0xC6, 0xC6, 0xC6, 0x00, 0x00, 0x00, 0x00},
    // B (66)
    {0x00, 0x00, 0xFC, 0x66, 0x66, 0x66, 0x7C, 0x66, 0x66, 0x66, 0x66, 0xFC, 0x00, 0x00, 0x00, 0x00},
    // C (67)
    {0x00, 0x00, 0x3C, 0x66, 0xC2, 0xC0, 0xC0, 0xC0, 0xC0, 0xC2, 0x66, 0x3C, 0x00, 0x00, 0x00, 0x00},
    // D (68)
    {0x00, 0x00, 0xF8, 0x6C, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x6C, 0xF8, 0x00, 0x00, 0x00, 0x00},
    // E (69)
    {0x00, 0x00, 0xFE, 0x66, 0x62, 0x68, 0x78, 0x68, 0x60, 0x62, 0x66, 0xFE, 0x00, 0x00, 0x00, 0x00},
    // F (70)
    {0x00, 0x00, 0xFE, 0x66, 0x62, 0x68, 0x78, 0x68, 0x60, 0x60, 0x60, 0xF0, 0x00, 0x00, 0x00, 0x00},
    // G (71)
    {0x00, 0x00, 0x3C, 0x66, 0xC2, 0xC0, 0xC0, 0xDE, 0xC6, 0xC6, 0x66, 0x3A, 0x00, 0x00, 0x00, 0x00},
    // H (72)
    {0x00, 0x00, 0xC6, 0xC6, 0xC6, 0xC6, 0xFE, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x00, 0x00, 0x00, 0x00},
    // I (73)
    {0x00, 0x00, 0x3C, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00, 0x00, 0x00, 0x00},
    // J (74)
    {0x00, 0x00, 0x1E, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0xCC, 0xCC, 0xCC, 0x78, 0x00, 0x00, 0x00, 0x00},
    // K (75)
    {0x00, 0x00, 0xE6, 0x66, 0x66, 0x6C, 0x78, 0x78, 0x6C, 0x66, 0x66, 0xE6, 0x00, 0x00, 0x00, 0x00},
    // L (76)
    {0x00, 0x00, 0xF0, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x62, 0x66, 0xFE, 0x00, 0x00, 0x00, 0x00},
    // M (77)
    {0x00, 0x00, 0x82, 0xC6, 0xEE, 0xFE, 0xFE, 0xD6, 0xC6, 0xC6, 0xC6, 0xC6, 0x00, 0x00, 0x00, 0x00},
    // N (78)
    {0x00, 0x00, 0xC6, 0xE6, 0xF6, 0xFE, 0xDE, 0xCE, 0xC6, 0xC6, 0xC6, 0xC6, 0x00, 0x00, 0x00, 0x00},
    // O (79)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // P (80)
    {0x00, 0x00, 0xFC, 0x66, 0x66, 0x66, 0x7C, 0x60, 0x60, 0x60, 0x60, 0xF0, 0x00, 0x00, 0x00, 0x00},
    // Q (81)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xD6, 0xDE, 0x7C, 0x0C, 0x0E, 0x00, 0x00},
    // R (82)
    {0x00, 0x00, 0xFC, 0x66, 0x66, 0x66, 0x7C, 0x6C, 0x66, 0x66, 0x66, 0xE6, 0x00, 0x00, 0x00, 0x00},
    // S (83)
    {0x00, 0x00, 0x7C, 0xC6, 0xC6, 0x60, 0x38, 0x0C, 0x06, 0xC6, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // T (84)
    {0x00, 0x00, 0xFF, 0xDB, 0x99, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00, 0x00, 0x00, 0x00},
    // U (85)
    {0x00, 0x00, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x7C, 0x00, 0x00, 0x00, 0x00},
    // V (86)
    {0x00, 0x00, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x6C, 0x38, 0x10, 0x00, 0x00, 0x00, 0x00},
    // W (87)
    {0x00, 0x00, 0xC6, 0xC6, 0xC6, 0xC6, 0xD6, 0xD6, 0xD6, 0xFE, 0xEE, 0x6C, 0x00, 0x00, 0x00, 0x00},
    // X (88)
    {0x00, 0x00, 0xC6, 0xC6, 0x6C, 0x7C, 0x38, 0x38, 0x7C, 0x6C, 0xC6, 0xC6, 0x00, 0x00, 0x00, 0x00},
    // Y (89)
    {0x00, 0x00, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00, 0x00, 0x00, 0x00},
    // Z (90)
    {0x00, 0x00, 0xFE, 0xC6, 0x8C, 0x18, 0x32, 0x64, 0xC6, 0xCC, 0xCC, 0xFE, 0x00, 0x00, 0x00, 0x00}
};

// Initialize GUI system
char gui_init(void) {
    // Clear GUI state
    memset(&gui_state, 0, sizeof(gui_state_t));
    
    // Initialize desktop
    gui_desktop_init();
    
    // Initialize default theme
    gui_theme_set_default();
    
    // Initialize font
    gui_font_init();
    
    // Clear frame buffer
    memset(gui_state.frame_buffer, 0, sizeof(gui_state.frame_buffer));
    
    gui_state.initialized = 1;
    return 0;
}

// Shutdown GUI system
char gui_shutdown(void) {
    gui_state.initialized = 0;
    gui_state.running = 0;
    return 0;
}

// Start GUI system
char gui_start(void) {
    if (!gui_state.initialized) {
        return -1;
    }
    
    gui_state.running = 1;
    gui_state.desktop_visible = 1;
    gui_state.mouse_visible = 1;
    
    // Show desktop
    gui_desktop_set_wallpaper("/usr/share/wallpapers/default.png");
    
    return 0;
}

// Stop GUI system
char gui_stop(void) {
    gui_state.running = 0;
    return 0;
}

// Update GUI system
char gui_update(void) {
    if (!gui_state.running) {
        return -1;
    }
    
    // Process events
    gui_process_events();
    
    // Update desktop
    // In real implementation, would update animations, etc.
    
    return 0;
}

// Render GUI system
char gui_render(void) {
    if (!gui_state.running) {
        return -1;
    }
    
    // Clear screen with desktop background
    gui_fill_rect(0, 0, GUI_SCREEN_WIDTH, GUI_SCREEN_HEIGHT, gui_state.theme.desktop_bg);
    
    // Render desktop
    gui_render_desktop();
    
    // Render windows (from back to front)
    window_t* window = gui_state.desktop.windows;
    while (window) {
        if (window->widget.visible) {
            gui_render_window(window);
        }
        window = window->next;
    }
    
    // Render mouse cursor
    if (gui_state.mouse_visible) {
        gui_render_mouse_cursor();
    }
    
    return 0;
}

// ============================================================================
// DESKTOP FUNCTIONS
// ============================================================================

char gui_desktop_init(void) {
    desktop_t* desktop = &gui_state.desktop;
    
    // Initialize desktop widget
    memset(desktop, 0, sizeof(desktop_t));
    desktop->widget.type = WIDGET_WINDOW;
    strcpy(desktop->widget.id, "desktop");
    desktop->widget.bounds.x = 0;
    desktop->widget.bounds.y = 0;
    desktop->widget.bounds.width = GUI_SCREEN_WIDTH;
    desktop->widget.bounds.height = GUI_SCREEN_HEIGHT;
    desktop->widget.visible = 1;
    desktop->widget.enabled = 1;
    
    // Set default wallpaper
    desktop->wallpaper_color = COLOR_BLUE;
    strcpy(desktop->wallpaper_path, "");
    
    // Initialize mouse
    desktop->mouse_pos.x = GUI_SCREEN_WIDTH / 2;
    desktop->mouse_pos.y = GUI_SCREEN_HEIGHT / 2;
    desktop->mouse_state = MOUSE_NONE;
    desktop->mouse_visible = 1;
    
    // Create taskbar
    desktop->taskbar = gui_widget_create(WIDGET_PANEL, "taskbar", 0, GUI_SCREEN_HEIGHT - 40, GUI_SCREEN_WIDTH, 40);
    if (desktop->taskbar) {
        desktop->taskbar->bg_color = COLOR_DARK_GRAY;
        desktop->taskbar->visible = 1;
    }
    
    // Create start button
    widget_t* start_button = gui_button_create("start_button", "Start", 5, GUI_SCREEN_HEIGHT - 35, 80, 30);
    if (start_button) {
        start_button->bg_color = COLOR_GRAY;
        start_button->fg_color = COLOR_WHITE;
        start_button->visible = 1;
        gui_widget_add_child(desktop->taskbar, start_button);
    }
    
    // Create clock
    desktop->clock = gui_label_create("clock", "00:00:00", GUI_SCREEN_WIDTH - 100, GUI_SCREEN_HEIGHT - 35, 95, 30);
    if (desktop->clock) {
        desktop->clock->bg_color = COLOR_DARK_GRAY;
        desktop->clock->fg_color = COLOR_WHITE;
        desktop->clock->visible = 1;
        gui_widget_add_child(desktop->taskbar, desktop->clock);
    }
    
    desktop->desktop_visible = 1;
    return 0;
}

char gui_desktop_set_wallpaper(const char* path) {
    if (!path) {
        return -1;
    }
    
    strcpy(gui_state.desktop.wallpaper_path, path);
    
    // In real implementation, would load and display wallpaper image
    // For now, just set a solid color
    gui_state.desktop.wallpaper_color = COLOR_BLUE;
    
    return 0;
}

char gui_desktop_set_theme(const char* theme_name) {
    if (!theme_name) {
        return -1;
    }
    
    return gui_theme_load(theme_name);
}

char gui_desktop_add_window(window_t* window) {
    if (!window) {
        return -1;
    }
    
    // Add to window list
    window->next = gui_state.desktop.windows;
    if (gui_state.desktop.windows) {
        gui_state.desktop.windows->prev = (struct window*)window;
    }
    gui_state.desktop.windows = window;
    gui_state.desktop.window_count++;
    
    // Set as active window
    gui_desktop_set_active_window(window);
    
    return 0;
}

char gui_desktop_remove_window(window_t* window) {
    if (!window) {
        return -1;
    }
    
    // Remove from window list
    if (window->prev) {
        ((window_t*)window->prev)->next = window->next;
    } else {
        gui_state.desktop.windows = window->next;
    }
    
    if (window->next) {
        window->next->prev = window->prev;
    }
    
    gui_state.desktop.window_count--;
    
    // Clear active window if this was it
    if (gui_state.desktop.active_window == window) {
        gui_state.desktop.active_window = window->next;
    }
    
    return 0;
}

char gui_desktop_set_active_window(window_t* window) {
    if (!window) {
        return -1;
    }
    
    gui_state.desktop.active_window = window;
    
    // Move window to top of list
    if (window != gui_state.desktop.windows) {
        gui_desktop_remove_window(window);
        gui_desktop_add_window(window);
    }
    
    return 0;
}

// ============================================================================
// WINDOW FUNCTIONS
// ============================================================================

window_t* gui_window_create(const char* title, int x, int y, int width, int height) {
    if (!title || width < 100 || height < 50) {
        return NULL;
    }
    
    // Allocate window
    window_t* window = malloc(sizeof(window_t));
    if (!window) {
        return NULL;
    }
    
    // Initialize window
    memset(window, 0, sizeof(window_t));
    
    // Initialize base widget
    window->widget.type = WIDGET_WINDOW;
    strcpy(window->widget.id, "window");
    window->widget.bounds.x = x;
    window->widget.bounds.y = y;
    window->widget.bounds.width = width;
    window->widget.bounds.height = height;
    window->widget.bg_color = gui_state.theme.window_bg;
    window->widget.fg_color = gui_state.theme.window_fg;
    window->widget.visible = 1;
    window->widget.enabled = 1;
    
    // Initialize window properties
    strcpy(window->title, title);
    window->state = WINDOW_NORMAL;
    window->resizable = 1;
    window->closable = 1;
    window->minimizable = 1;
    window->maximizable = 1;
    window->modal = 0;
    window->always_on_top = 0;
    
    // Calculate client area (excluding title bar)
    window->client_area.x = x + 2;
    window->client_area.y = y + 30; // Title bar height
    window->client_area.width = width - 4;
    window->client_area.height = height - 32;
    
    // Create title bar
    window->title_bar = gui_widget_create(WIDGET_PANEL, "title_bar", 0, 0, width, 30);
    if (window->title_bar) {
        window->title_bar->bg_color = COLOR_DARK_GRAY;
        window->title_bar->fg_color = COLOR_WHITE;
        window->title_bar->visible = 1;
        gui_widget_add_child(&window->widget, window->title_bar);
    }
    
    // Create close button
    window->close_button = gui_button_create("close_button", "X", width - 25, 5, 20, 20);
    if (window->close_button) {
        window->close_button->bg_color = COLOR_RED;
        window->close_button->fg_color = COLOR_WHITE;
        window->close_button->visible = 1;
        gui_widget_add_child(window->title_bar, window->close_button);
    }
    
    // Add to desktop
    gui_desktop_add_window(window);
    
    return window;
}

char gui_window_destroy(window_t* window) {
    if (!window) {
        return -1;
    }
    
    // Remove from desktop
    gui_desktop_remove_window(window);
    
    // Free window
    free(window);
    
    return 0;
}

char gui_window_show(window_t* window) {
    if (!window) {
        return -1;
    }
    
    window->widget.visible = 1;
    window->state = WINDOW_NORMAL;
    
    return 0;
}

char gui_window_hide(window_t* window) {
    if (!window) {
        return -1;
    }
    
    window->widget.visible = 0;
    
    return 0;
}

char gui_window_close(window_t* window) {
    if (!window) {
        return -1;
    }
    
    if (window->closable) {
        gui_window_destroy(window);
    }
    
    return 0;
}

// ============================================================================
// WIDGET FUNCTIONS
// ============================================================================

widget_t* gui_widget_create(widget_type_t type, const char* id, int x, int y, int width, int height) {
    widget_t* widget = malloc(sizeof(widget_t));
    if (!widget) {
        return NULL;
    }
    
    memset(widget, 0, sizeof(widget_t));
    
    widget->type = type;
    if (id) {
        strcpy(widget->id, id);
    }
    widget->bounds.x = x;
    widget->bounds.y = y;
    widget->bounds.width = width;
    widget->bounds.height = height;
    widget->bg_color = COLOR_LIGHT_GRAY;
    widget->fg_color = COLOR_BLACK;
    widget->border_color = COLOR_DARK_GRAY;
    widget->state = WIDGET_NORMAL;
    widget->visible = 1;
    widget->enabled = 1;
    widget->focused = 0;
    widget->tab_stop = 1;
    
    return widget;
}

char gui_widget_destroy(widget_t* widget) {
    if (!widget) {
        return -1;
    }
    
    // Destroy children
    for (int i = 0; i < widget->child_count; i++) {
        gui_widget_destroy(widget->children[i]);
    }
    
    // Remove from parent
    if (widget->parent) {
        for (int i = 0; i < widget->parent->child_count; i++) {
            if (widget->parent->children[i] == widget) {
                // Shift remaining children
                for (int j = i; j < widget->parent->child_count - 1; j++) {
                    widget->parent->children[j] = widget->parent->children[j + 1];
                }
                widget->parent->child_count--;
                break;
            }
        }
    }
    
    free(widget);
    return 0;
}

char gui_widget_add_child(widget_t* parent, widget_t* child) {
    if (!parent || !child || parent->child_count >= 16) {
        return -1;
    }
    
    parent->children[parent->child_count] = child;
    child->parent = parent;
    parent->child_count++;
    
    return 0;
}

widget_t* gui_button_create(const char* id, const char* text, int x, int y, int width, int height) {
    widget_t* button = gui_widget_create(WIDGET_BUTTON, id, x, y, width, height);
    if (!button) {
        return NULL;
    }
    
    if (text) {
        strcpy(button->text, text);
    }
    button->bg_color = COLOR_LIGHT_GRAY;
    button->fg_color = COLOR_BLACK;
    button->border_color = COLOR_DARK_GRAY;
    
    return button;
}

widget_t* gui_label_create(const char* id, const char* text, int x, int y, int width, int height) {
    widget_t* label = gui_widget_create(WIDGET_LABEL, id, x, y, width, height);
    if (!label) {
        return NULL;
    }
    
    if (text) {
        strcpy(label->text, text);
    }
    label->bg_color = COLOR_TRANSPARENT;
    label->fg_color = COLOR_BLACK;
    
    return label;
}

// ============================================================================
// RENDERING FUNCTIONS
// ============================================================================

char gui_render_desktop(void) {
    desktop_t* desktop = &gui_state.desktop;
    
    // Render wallpaper
    gui_fill_rect(0, 0, GUI_SCREEN_WIDTH, GUI_SCREEN_HEIGHT - 40, desktop->wallpaper_color);
    
    // Render taskbar
    if (desktop->taskbar && desktop->taskbar->visible) {
        gui_render_widget(desktop->taskbar);
    }
    
    return 0;
}

char gui_render_window(window_t* window) {
    if (!window || !window->widget.visible) {
        return -1;
    }
    
    // Render window background
    gui_fill_rect(window->widget.bounds.x, window->widget.bounds.y, 
                  window->widget.bounds.width, window->widget.bounds.height, 
                  window->widget.bg_color);
    
    // Render window border
    gui_draw_rect(window->widget.bounds.x, window->widget.bounds.y, 
                  window->widget.bounds.width, window->widget.bounds.height, 
                  window->widget.border_color);
    
    // Render title bar
    if (window->title_bar && window->title_bar->visible) {
        gui_render_widget(window->title_bar);
    }
    
    // Render window title
    if (strlen(window->title) > 0) {
        gui_render_text(window->title, window->widget.bounds.x + 10, 
                       window->widget.bounds.y + 8, COLOR_WHITE);
    }
    
    // Render child widgets
    widget_t* child = window->first_child;
    while (child) {
        if (child->visible) {
            gui_render_widget(child);
        }
        child = child->next;
    }
    
    return 0;
}

char gui_render_widget(widget_t* widget) {
    if (!widget || !widget->visible) {
        return -1;
    }
    
    // Render based on widget type
    switch (widget->type) {
        case WIDGET_BUTTON:
            return gui_render_button(widget);
        case WIDGET_LABEL:
            return gui_render_label(widget);
        case WIDGET_PANEL:
            return gui_render_panel(widget);
        default:
            return gui_render_generic_widget(widget);
    }
}

char gui_render_button(widget_t* widget) {
    // Render button background
    rgba_t bg_color = widget->bg_color;
    
    if (widget->state == WIDGET_HOVER) {
        bg_color = gui_state.theme.button_hover;
    } else if (widget->state == WIDGET_PRESSED) {
        bg_color = gui_state.theme.button_pressed;
    }
    
    gui_fill_rect(widget->bounds.x, widget->bounds.y, 
                  widget->bounds.width, widget->bounds.height, bg_color);
    
    // Render button border
    gui_draw_rect(widget->bounds.x, widget->bounds.y, 
                  widget->bounds.width, widget->bounds.height, 
                  widget->border_color);
    
    // Render button text
    if (strlen(widget->text) > 0) {
        int text_x = widget->bounds.x + (widget->bounds.width - gui_font_get_width(widget->text)) / 2;
        int text_y = widget->bounds.y + (widget->bounds.height - gui_font_get_height()) / 2;
        gui_render_text(widget->text, text_x, text_y, widget->fg_color);
    }
    
    return 0;
}

char gui_render_label(widget_t* widget) {
    // Render label text
    if (strlen(widget->text) > 0) {
        gui_render_text(widget->text, widget->bounds.x, widget->bounds.y, widget->fg_color);
    }
    
    return 0;
}

char gui_render_panel(widget_t* widget) {
    // Render panel background
    gui_fill_rect(widget->bounds.x, widget->bounds.y, 
                  widget->bounds.width, widget->bounds.height, 
                  widget->bg_color);
    
    // Render panel border
    gui_draw_rect(widget->bounds.x, widget->bounds.y, 
                  widget->bounds.width, widget->bounds.height, 
                  widget->border_color);
    
    // Render child widgets
    for (int i = 0; i < widget->child_count; i++) {
        if (widget->children[i]->visible) {
            gui_render_widget(widget->children[i]);
        }
    }
    
    return 0;
}

char gui_render_generic_widget(widget_t* widget) {
    // Default rendering - just draw background and border
    gui_fill_rect(widget->bounds.x, widget->bounds.y, 
                  widget->bounds.width, widget->bounds.height, 
                  widget->bg_color);
    
    gui_draw_rect(widget->bounds.x, widget->bounds.y, 
                  widget->bounds.width, widget->bounds.height, 
                  widget->border_color);
    
    return 0;
}

char gui_render_text(const char* text, int x, int y, rgba_t color) {
    if (!text) {
        return -1;
    }
    
    int current_x = x;
    int current_y = y;
    
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        
        if (c >= 32 && c <= 126) {
            gui_font_render_char(c, current_x, current_y, color);
            current_x += GUI_FONT_WIDTH;
        } else if (c == '\n') {
            current_x = x;
            current_y += GUI_FONT_HEIGHT;
        }
    }
    
    return 0;
}

char gui_render_mouse_cursor(void) {
    point_t pos = gui_state.desktop.mouse_pos;
    
    // Draw simple arrow cursor
    gui_set_pixel(pos.x, pos.y, COLOR_BLACK);
    gui_set_pixel(pos.x + 1, pos.y, COLOR_BLACK);
    gui_set_pixel(pos.x + 2, pos.y, COLOR_BLACK);
    gui_set_pixel(pos.x, pos.y + 1, COLOR_BLACK);
    gui_set_pixel(pos.x + 1, pos.y + 1, COLOR_BLACK);
    gui_set_pixel(pos.x, pos.y + 2, COLOR_BLACK);
    
    return 0;
}

// ============================================================================
// GRAPHICS PRIMITIVES
// ============================================================================

char gui_set_pixel(int x, int y, rgba_t color) {
    if (x < 0 || x >= GUI_SCREEN_WIDTH || y < 0 || y >= GUI_SCREEN_HEIGHT) {
        return -1;
    }
    
    // Convert RGBA to 32-bit color
    uint32_t pixel_color = (color.a << 24) | (color.r << 16) | (color.g << 8) | color.b;
    gui_state.frame_buffer[y * GUI_SCREEN_WIDTH + x] = pixel_color;
    
    return 0;
}

rgba_t gui_get_pixel(int x, int y) {
    if (x < 0 || x >= GUI_SCREEN_WIDTH || y < 0 || y >= GUI_SCREEN_HEIGHT) {
        return COLOR_BLACK;
    }
    
    uint32_t pixel_color = gui_state.frame_buffer[y * GUI_SCREEN_WIDTH + x];
    rgba_t color;
    color.a = (pixel_color >> 24) & 0xFF;
    color.r = (pixel_color >> 16) & 0xFF;
    color.g = (pixel_color >> 8) & 0xFF;
    color.b = pixel_color & 0xFF;
    
    return color;
}

char gui_fill_rect(int x, int y, int width, int height, rgba_t color) {
    for (int py = y; py < y + height; py++) {
        for (int px = x; px < x + width; px++) {
            gui_set_pixel(px, py, color);
        }
    }
    
    return 0;
}

char gui_draw_rect(int x, int y, int width, int height, rgba_t color) {
    // Draw top and bottom edges
    for (int px = x; px < x + width; px++) {
        gui_set_pixel(px, y, color);
        gui_set_pixel(px, y + height - 1, color);
    }
    
    // Draw left and right edges
    for (int py = y; py < y + height; py++) {
        gui_set_pixel(x, py, color);
        gui_set_pixel(x + width - 1, py, color);
    }
    
    return 0;
}

// ============================================================================
// FONT FUNCTIONS
// ============================================================================

char gui_font_init(void) {
    // Font is already initialized with static data
    return 0;
}

char gui_font_render_char(char c, int x, int y, rgba_t color) {
    if (c < 32 || c > 126) {
        return -1;
    }
    
    const uint8_t* char_data = font_data[c - 32];
    
    for (int row = 0; row < 16; row++) {
        uint8_t byte = char_data[row];
        
        for (int col = 0; col < 8; col++) {
            if (byte & (0x80 >> col)) {
                gui_set_pixel(x + col, y + row, color);
            }
        }
    }
    
    return 0;
}

int gui_font_get_width(const char* text) {
    if (!text) {
        return 0;
    }
    
    int width = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 32 && text[i] <= 126) {
            width += GUI_FONT_WIDTH;
        }
    }
    
    return width;
}

int gui_font_get_height(void) {
    return GUI_FONT_HEIGHT;
}

// ============================================================================
// THEME FUNCTIONS
// ============================================================================

char gui_theme_set_default(void) {
    theme_t* theme = &gui_state.theme;
    
    strcpy(theme->name, "Default");
    theme->window_bg = COLOR_LIGHT_GRAY;
    theme->window_fg = COLOR_BLACK;
    theme->button_bg = COLOR_LIGHT_GRAY;
    theme->button_fg = COLOR_BLACK;
    theme->button_hover = COLOR_WHITE;
    theme->button_pressed = COLOR_GRAY;
    theme->desktop_bg = COLOR_BLUE;
    theme->taskbar_bg = COLOR_DARK_GRAY;
    theme->menu_bg = COLOR_LIGHT_GRAY;
    theme->menu_fg = COLOR_BLACK;
    theme->text_color = COLOR_BLACK;
    theme->border_color = COLOR_DARK_GRAY;
    theme->selection_color = COLOR_BLUE;
    
    return 0;
}

char gui_theme_load(const char* theme_name) {
    // In real implementation, would load theme from file
    // For now, just use default theme
    return gui_theme_set_default();
}

// ============================================================================
// EVENT HANDLING
// ============================================================================

char gui_process_events(void) {
    // In real implementation, would get events from input devices
    // For now, just simulate some basic events
    
    return 0;
}

// Transparent color definition
#define COLOR_TRANSPARENT ((rgba_t){0, 0, 0, 0})
