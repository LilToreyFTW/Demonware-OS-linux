/* Demonware-OS GUI Desktop Environment */
#ifndef GUI_H
#define GUI_H

#include "types.h"
#include "fs.h"

// GUI constants
#define GUI_MAX_WINDOWS 64            // Maximum windows on screen
#define GUI_MAX_WIDGETS 256           // Maximum widgets per window
#define GUI_SCREEN_WIDTH 1024         // Screen width in pixels
#define GUI_SCREEN_HEIGHT 768         // Screen height in pixels
#define GUI_BPP 32                    // Bits per pixel
#define GUI_FONT_WIDTH 8              // Font character width
#define GUI_FONT_HEIGHT 16            // Font character height

// Colors (RGBA format)
typedef struct {
    uint8_t r, g, b, a;              // Red, Green, Blue, Alpha
} rgba_t;

// Predefined colors
#define COLOR_BLACK     ((rgba_t){0, 0, 0, 255})
#define COLOR_WHITE     ((rgba_t){255, 255, 255, 255})
#define COLOR_RED       ((rgba_t){255, 0, 0, 255})
#define COLOR_GREEN     ((rgba_t){0, 255, 0, 255})
#define COLOR_BLUE      ((rgba_t){0, 0, 255, 255})
#define COLOR_GRAY      ((rgba_t){128, 128, 128, 255})
#define COLOR_LIGHT_GRAY ((rgba_t){192, 192, 192, 255})
#define COLOR_DARK_GRAY  ((rgba_t){64, 64, 64, 255})
#define COLOR_YELLOW    ((rgba_t){255, 255, 0, 255})
#define COLOR_CYAN      ((rgba_t){0, 255, 255, 255})
#define COLOR_MAGENTA   ((rgba_t){255, 0, 255, 255})

// Widget types
typedef enum {
    WIDGET_WINDOW = 0,              // Window widget
    WIDGET_BUTTON = 1,              // Button widget
    WIDGET_LABEL = 2,               // Label widget
    WIDGET_TEXTBOX = 3,             // Text input box
    WIDGET_CHECKBOX = 4,            // Checkbox widget
    WIDGET_RADIO = 5,               // Radio button
    WIDGET_LISTBOX = 6,             // List box
    WIDGET_COMBOBOX = 7,            // Combo box (dropdown)
    WIDGET_SCROLLBAR = 8,          // Scroll bar
    WIDGET_MENU = 9,                // Menu bar
    WIDGET_MENUITEM = 10,           // Menu item
    WIDGET_ICON = 11,               // Icon widget
    WIDGET_PROGRESS = 12,           // Progress bar
    WIDGET_TAB = 13,                // Tab control
    WIDGET_PANEL = 14,              // Panel container
    WIDGET_IMAGE = 15,              // Image widget
    WIDGET_CUSTOM = 16              // Custom widget
} widget_type_t;

// Window states
typedef enum {
    WINDOW_NORMAL = 0,             // Normal window
    WINDOW_MINIMIZED = 1,           // Minimized window
    WINDOW_MAXIMIZED = 2,           // Maximized window
    WINDOW_HIDDEN = 3               // Hidden window
} window_state_t;

// Widget states
typedef enum {
    WIDGET_NORMAL = 0,             // Normal state
    WIDGET_HOVER = 1,               // Mouse hover
    WIDGET_PRESSED = 2,             // Mouse pressed
    WIDGET_FOCUSED = 3,             // Widget has focus
    WIDGET_DISABLED = 4             // Widget disabled
} widget_state_t;

// Event types
typedef enum {
    EVENT_NONE = 0,                // No event
    EVENT_MOUSE_MOVE = 1,           // Mouse movement
    EVENT_MOUSE_CLICK = 2,          // Mouse click
    EVENT_MOUSE_DOUBLE_CLICK = 3,   // Mouse double click
    EVENT_MOUSE_DOWN = 4,           // Mouse button down
    EVENT_MOUSE_UP = 5,             // Mouse button up
    EVENT_KEY_PRESS = 6,            // Key press
    EVENT_KEY_RELEASE = 7,          // Key release
    EVENT_WINDOW_CLOSE = 8,         // Window close
    EVENT_WINDOW_RESIZE = 9,        // Window resize
    EVENT_WIDGET_CLICK = 10,        // Widget click
    EVENT_WIDGET_CHANGE = 11,       // Widget value change
    EVENT_MENU_SELECT = 12          // Menu item selected
} event_type_t;

// Mouse buttons
typedef enum {
    MOUSE_NONE = 0,                // No button
    MOUSE_LEFT = 1,                 // Left button
    MOUSE_RIGHT = 2,                // Right button
    MOUSE_MIDDLE = 3                // Middle button
} mouse_button_t;

// Key codes (simplified)
typedef enum {
    KEY_NONE = 0,
    KEY_A = 1, KEY_B = 2, KEY_C = 3, KEY_D = 4, KEY_E = 5, KEY_F = 6,
    KEY_G = 7, KEY_H = 8, KEY_I = 9, KEY_J = 10, KEY_K = 11, KEY_L = 12,
    KEY_M = 13, KEY_N = 14, KEY_O = 15, KEY_P = 16, KEY_Q = 17, KEY_R = 18,
    KEY_S = 19, KEY_T = 20, KEY_U = 21, KEY_V = 22, KEY_W = 23, KEY_X = 24,
    KEY_Y = 25, KEY_Z = 26,
    KEY_0 = 27, KEY_1 = 28, KEY_2 = 29, KEY_3 = 30, KEY_4 = 31,
    KEY_5 = 32, KEY_6 = 33, KEY_7 = 34, KEY_8 = 35, KEY_9 = 36,
    KEY_SPACE = 37, KEY_ENTER = 38, KEY_ESCAPE = 39, KEY_TAB = 40,
    KEY_BACKSPACE = 41, KEY_DELETE = 42,
    KEY_UP = 43, KEY_DOWN = 44, KEY_LEFT = 45, KEY_RIGHT = 46,
    KEY_F1 = 47, KEY_F2 = 48, KEY_F3 = 49, KEY_F4 = 50,
    KEY_F5 = 51, KEY_F6 = 52, KEY_F7 = 53, KEY_F8 = 54,
    KEY_F9 = 55, KEY_F10 = 56, KEY_F11 = 57, KEY_F12 = 58,
    KEY_SHIFT = 59, KEY_CTRL = 60, KEY_ALT = 61
} key_code_t;

// Rectangle structure
typedef struct {
    int x, y;                       // Top-left corner
    int width, height;              // Dimensions
} rect_t;

// Point structure
typedef struct {
    int x, y;                       // Coordinates
} point_t;

// Size structure
typedef struct {
    int width, height;              // Dimensions
} size_t;

// Event structure
typedef struct {
    event_type_t type;             // Event type
    uint32_t timestamp;            // Event timestamp
    point_t mouse_pos;             // Mouse position
    mouse_button_t mouse_button;   // Mouse button state
    key_code_t key_code;           // Key code
    uint8_t key_shift;             // Shift key state
    uint8_t key_ctrl;              // Ctrl key state
    uint8_t key_alt;               // Alt key state
    void* widget;                  // Target widget
    void* window;                  // Target window
} event_t;

// Widget structure
typedef struct widget {
    widget_type_t type;            // Widget type
    char id[64];                   // Widget ID
    rect_t bounds;                 // Widget bounds
    rgba_t bg_color;               // Background color
    rgba_t fg_color;               // Foreground color
    rgba_t border_color;           // Border color
    widget_state_t state;          // Widget state
    uint8_t visible;               // Widget visible
    uint8_t enabled;               // Widget enabled
    uint8_t focused;               // Widget has focus
    uint8_t tab_stop;              // Tab stop enabled
    char text[256];                // Widget text
    char tooltip[128];             // Tooltip text
    struct widget* parent;         // Parent widget
    struct widget* children[16];   // Child widgets
    uint8_t child_count;           // Number of children
    void (*on_click)(struct widget* w); // Click handler
    void (*on_change)(struct widget* w); // Change handler
    void (*on_paint)(struct widget* w);  // Paint handler
    void* user_data;               // User data
} widget_t;

// Window structure
typedef struct {
    widget_t widget;                // Base widget
    char title[128];               // Window title
    window_state_t state;          // Window state
    rect_t client_area;            // Client area
    uint8_t resizable;             // Window resizable
    uint8_t closable;              // Window closable
    uint8_t minimizable;           // Window minimizable
    uint8_t maximizable;           // Window maximizable
    uint8_t modal;                 // Modal window
    uint8_t always_on_top;         // Always on top
    widget_t* title_bar;           // Title bar widget
    widget_t* close_button;        // Close button
    widget_t* minimize_button;     // Minimize button
    widget_t* maximize_button;     // Maximize button
    widget_t* menu_bar;            // Menu bar
    widget_t* first_child;         // First child widget
    widget_t* focused_child;       // Focused child widget
    struct window* next;           // Next window in list
    struct window* prev;           // Previous window in list
} window_t;

// Desktop structure
typedef struct {
    widget_t widget;                // Desktop widget
    rgba_t wallpaper_color;        // Wallpaper color
    char wallpaper_path[512];      // Wallpaper image path
    widget_t* taskbar;             // Taskbar widget
    widget_t* start_menu;          // Start menu widget
    widget_t* clock;               // Clock widget
    widget_t* system_tray;         // System tray widget
    window_t* windows;             // Window list
    window_t* active_window;       // Active window
    uint32_t window_count;         // Number of windows
    point_t mouse_pos;             // Mouse position
    mouse_button_t mouse_state;    // Mouse button state
    uint8_t mouse_visible;         // Mouse cursor visible
    uint8_t desktop_visible;       // Desktop visible
    char theme_name[64];           // Current theme name
} desktop_t;

// Theme structure
typedef struct {
    char name[64];                 // Theme name
    rgba_t window_bg;              // Window background
    rgba_t window_fg;              // Window foreground
    rgba_t button_bg;              // Button background
    rgba_t button_fg;              // Button foreground
    rgba_t button_hover;           // Button hover color
    rgba_t button_pressed;         // Button pressed color
    rgba_t desktop_bg;             // Desktop background
    rgba_t taskbar_bg;             // Taskbar background
    rgba_t menu_bg;                // Menu background
    rgba_t menu_fg;                // Menu foreground
    rgba_t text_color;             // Text color
    rgba_t border_color;           // Border color
    rgba_t selection_color;        // Selection color
} theme_t;

// GUI state structure
typedef struct {
    desktop_t desktop;              // Desktop
    theme_t theme;                 // Current theme
    theme_t themes[16];            // Available themes
    uint32_t theme_count;           // Number of themes
    uint8_t initialized;           // GUI initialized
    uint8_t running;               // GUI running
    uint32_t frame_buffer[GUI_SCREEN_WIDTH * GUI_SCREEN_HEIGHT]; // Frame buffer
    event_t current_event;         // Current event
    uint8_t event_pending;         // Event pending
} gui_state_t;

// GUI functions
char gui_init(void);
char gui_shutdown(void);
char gui_start(void);
char gui_stop(void);
char gui_update(void);
char gui_render(void);

// Desktop functions
char gui_desktop_init(void);
char gui_desktop_set_wallpaper(const char* path);
char gui_desktop_set_theme(const char* theme_name);
char gui_desktop_add_window(window_t* window);
char gui_desktop_remove_window(window_t* window);
char gui_desktop_set_active_window(window_t* window);

// Window functions
window_t* gui_window_create(const char* title, int x, int y, int width, int height);
char gui_window_destroy(window_t* window);
char gui_window_show(window_t* window);
char gui_window_hide(window_t* window);
char gui_window_minimize(window_t* window);
char gui_window_maximize(window_t* window);
char gui_window_restore(window_t* window);
char gui_window_close(window_t* window);
char gui_window_move(window_t* window, int x, int y);
char gui_window_resize(window_t* window, int width, int height);
char gui_window_set_title(window_t* window, const char* title);

// Widget functions
widget_t* gui_widget_create(widget_type_t type, const char* id, int x, int y, int width, int height);
char gui_widget_destroy(widget_t* widget);
char gui_widget_set_text(widget_t* widget, const char* text);
char gui_widget_set_bounds(widget_t* widget, int x, int y, int width, int height);
char gui_widget_set_color(widget_t* widget, rgba_t bg_color, rgba_t fg_color);
char gui_widget_show(widget_t* widget);
char gui_widget_hide(widget_t* widget);
char gui_widget_enable(widget_t* widget);
char gui_widget_disable(widget_t* widget);
char gui_widget_focus(widget_t* widget);
char gui_widget_add_child(widget_t* parent, widget_t* child);

// Specific widget creation functions
widget_t* gui_button_create(const char* id, const char* text, int x, int y, int width, int height);
widget_t* gui_label_create(const char* id, const char* text, int x, int y, int width, int height);
widget_t* gui_textbox_create(const char* id, const char* text, int x, int y, int width, int height);
widget_t* gui_checkbox_create(const char* id, const char* text, int x, int y, int width, int height);
widget_t* gui_listbox_create(const char* id, int x, int y, int width, int height);
widget_t* gui_menu_create(const char* id, int x, int y, int width, int height);
widget_t* gui_progress_create(const char* id, int x, int y, int width, int height);

// Event handling
char gui_process_events(void);
char gui_handle_mouse_event(event_t* event);
char gui_handle_keyboard_event(event_t* event);
char gui_handle_window_event(event_t* event);
char gui_handle_widget_event(event_t* event);

// Rendering functions
char gui_render_desktop(void);
char gui_render_window(window_t* window);
char gui_render_widget(widget_t* widget);
char gui_render_text(const char* text, int x, int y, rgba_t color);
char gui_render_rect(int x, int y, int width, int height, rgba_t color);
char gui_render_line(int x1, int y1, int x2, int y2, rgba_t color);
char gui_render_circle(int x, int y, int radius, rgba_t color);
char gui_render_image(const char* path, int x, int y, int width, int height);

// Graphics primitives
char gui_set_pixel(int x, int y, rgba_t color);
rgba_t gui_get_pixel(int x, int y);
char gui_fill_rect(int x, int y, int width, int height, rgba_t color);
char gui_draw_rect(int x, int y, int width, int height, rgba_t color);
char gui_draw_line(int x1, int y1, int x2, int y2, rgba_t color);
char gui_draw_circle(int x, int y, int radius, rgba_t color);
char gui_draw_text(const char* text, int x, int y, rgba_t color);

// Font functions
char gui_font_init(void);
char gui_font_render_char(char c, int x, int y, rgba_t color);
char gui_font_render_string(const char* text, int x, int y, rgba_t color);
int gui_font_get_width(const char* text);
int gui_font_get_height(void);

// Theme functions
char gui_theme_load(const char* theme_name);
char gui_theme_save(const char* theme_name);
char gui_theme_set_default(void);
theme_t* gui_theme_get_current(void);

// Utility functions
char gui_point_in_rect(point_t point, rect_t rect);
char gui_rect_intersect(rect_t rect1, rect_t rect2);
char gui_rect_union(rect_t rect1, rect_t rect2, rect_t* result);
char gui_color_blend(rgba_t color1, rgba_t color2, float factor, rgba_t* result);

#endif // GUI_H
