/* Demonware-OS Setup/Installation System Implementation */
#include "setup.h"
#include "kernel.h"
#include "graphics.h"
#include <string.h>

// Forward declarations for freestanding environment
void* malloc(size_t size);
void free(void* ptr);

// Function declarations
void setup_show_graphical_welcome(void);

// Global setup state
static setup_state_data_t setup_state;

// Keyboard layout names
static const char* keyboard_layout_names[] = {
    "US QWERTY",
    "UK QWERTY", 
    "German QWERTZ",
    "French AZERTY",
    "Spanish QWERTY",
    "Italian QWERTY",
    "Portuguese QWERTY",
    "Russian JCUKEN",
    "Chinese Pinyin",
    "Japanese JIS",
    "Korean 2-Set",
    "Nordic"
};

// Language names
static const char* language_names[] = {
    "English",
    "Español",
    "Français",
    "Deutsch",
    "Italiano",
    "Português",
    "Русский",
    "中文",
    "日本語",
    "한국어",
    "Norsk"
};

// User type names
static const char* user_type_names[] = {
    "Guest",
    "User",
    "Administrator"
};

// Initialize setup system
char setup_init(void) {
    // Clear setup state
    memset(&setup_state, 0, sizeof(setup_state_t));
    
    // Load configuration from disk (simplified)
    setup_load_config();
    
    // Set defaults if no config found
    if (setup_state.config.setup_completed == 0) {
        strcpy(setup_state.config.hostname, "demonware-os");
        strcpy(setup_state.config.language, "en");
        setup_state.config.keyboard_layout = KB_LAYOUT_US;
        setup_state.config.require_password = 1;
        setup_state.config.security_level = 1; // Medium
        setup_state.config.network_enabled = 1;
        setup_state.config.sound_enabled = 1;
        setup_state.config.auto_start_setup = 1;
        
        // Create default admin user
        strcpy(setup_state.users[0].username, "admin");
        strcpy(setup_state.users[0].full_name, "System Administrator");
        strcpy(setup_state.users[0].email, "admin@demonware-os.local");
        setup_state.users[0].user_type = USER_TYPE_ADMIN;
        setup_state.users[0].user_id = 1;
        setup_state.users[0].group_id = 1;
        setup_state.users[0].keyboard_layout = KB_LAYOUT_US;
        setup_state.users[0].default_perms = PERM_READ | PERM_WRITE | PERM_EXECUTE;
        setup_state.users[0].auto_login = 0;
        setup_state.users[0].theme_id = 0;
        
        setup_state.user_count = 1;
        setup_state.current_user = setup_state.users[0];
        setup_state.setup_complete = 1;
    }
    
    return 0;
}

// Start setup wizard
char setup_wizard_start(void) {
    setup_state.state = SETUP_STATE_WELCOME;
    setup_state.setup_complete = 0;
    
    // Initialize graphics mode for setup
    graphics_init(GRAPHICS_MODE_1024x768_32);
    
    // Show graphical setup screen with background.jpg
    setup_show_graphical_welcome();
    
    return 0;
}

// Show graphical setup welcome screen with background.jpg
void setup_show_graphical_welcome(void) {
    // Load and display background.jpg as setup background
    // TODO: Load actual assets/background.jpg file from disk
    // For now, create a placeholder representing your background.jpg
    image_t* setup_bg = (image_t*)malloc(sizeof(image_t));
    if (setup_bg) {
        setup_bg->width = 1024;
        setup_bg->height = 768;
        setup_bg->pixels = (uint32_t*)malloc(setup_bg->width * setup_bg->height * sizeof(uint32_t));
        
        if (setup_bg->pixels) {
            // Create a setup background pattern (representing your background.jpg)
            for (uint32_t y = 0; y < setup_bg->height; y++) {
                for (uint32_t x = 0; x < setup_bg->width; x++) {
                    // Setup theme - professional blue gradient
                    uint8_t r = 20 + (x * 30) / setup_bg->width;
                    uint8_t g = 30 + (y * 25) / setup_bg->height;
                    uint8_t b = 50 + ((x + y) * 20) / (setup_bg->width + setup_bg->height);
                    
                    // Add subtle pattern
                    if ((x / 40 + y / 40) % 2 == 0) {
                        r += 5;
                        g += 5;
                        b += 10;
                    }
                    
                    setup_bg->pixels[y * setup_bg->width + x] = (255 << 24) | (r << 16) | (g << 8) | b;
                }
            }
            
            // Draw the background image filling entire screen
            graphics_draw_image(setup_bg, 0, 0);
            
            free(setup_bg->pixels);
        }
        free(setup_bg);
    }
    
    // Add semi-transparent overlay for text readability
    for (uint32_t y = 150; y < 550; y++) {
        for (uint32_t x = 150; x < 874; x++) {
            rgba_t current = graphics_get_pixel(x, y);
            rgba_t overlay = {0, 0, 0, 160}; // Semi-transparent black
            rgba_t blended = {
                .r = (current.r * (255 - overlay.a) + overlay.r * overlay.a) / 255,
                .g = (current.g * (255 - overlay.a) + overlay.g * overlay.a) / 255,
                .b = (current.b * (255 - overlay.a) + overlay.b * overlay.a) / 255,
                .a = 255
            };
            graphics_set_pixel(x, y, blended);
        }
    }
    
    // Draw setup window
    uint32_t window_x = 200;
    uint32_t window_y = 200;
    uint32_t window_width = 624;
    uint32_t window_height = 300;
    
    // Window background
    graphics_fill_rect(window_x, window_y, window_width, window_height, (rgba_t){40, 40, 50, 230});
    
    // Window border
    graphics_draw_rect(window_x, window_y, window_width, window_height, (rgba_t){100, 100, 120, 255});
    
    // Title bar
    graphics_fill_rect(window_x, window_y, window_width, 40, (rgba_t){60, 0, 0, 255});
    graphics_draw_text_centered(window_y + 25, "Demonware-OS Setup", (rgba_t){255, 255, 255, 255}, 20);
    
    // Welcome text
    graphics_draw_text(window_x + 30, window_y + 70, "Welcome to Demonware-OS!", (rgba_t){255, 255, 255, 255}, 18);
    graphics_draw_text(window_x + 30, window_y + 100, "This wizard will help you configure:", (rgba_t){200, 200, 220, 255}, 14);
    graphics_draw_text(window_x + 50, window_y + 130, "• User accounts and security", (rgba_t){180, 180, 200, 255}, 12);
    graphics_draw_text(window_x + 50, window_y + 150, "• System preferences", (rgba_t){180, 180, 200, 255}, 12);
    graphics_draw_text(window_x + 50, window_y + 170, "• Network and services", (rgba_t){180, 180, 200, 255}, 12);
    graphics_draw_text(window_x + 50, window_y + 190, "• Advanced configuration", (rgba_t){180, 180, 200, 255}, 12);
    
    // Continue button
    graphics_fill_rect(window_x + 250, window_y + 250, 124, 30, (rgba_t){80, 0, 0, 255});
    graphics_draw_rect(window_x + 250, window_y + 250, 124, 30, (rgba_t){120, 0, 0, 255});
    graphics_draw_text_centered(window_y + 268, "Continue", (rgba_t){255, 255, 255, 255}, 14);
}

char setup_wizard_next(void) {
    switch (setup_state.state) {
        case SETUP_STATE_WELCOME:
            setup_state.state = SETUP_STATE_LANGUAGE;
            setup_show_language_selection();
            break;
            
        case SETUP_STATE_LANGUAGE:
            setup_state.state = SETUP_STATE_KEYBOARD;
            setup_show_keyboard_selection();
            break;
            
        case SETUP_STATE_KEYBOARD:
            setup_state.state = SETUP_STATE_USERS;
            setup_show_user_management();
            break;
            
        case SETUP_STATE_USERS:
            setup_state.state = SETUP_STATE_NETWORK;
            setup_show_network_config();
            break;
            
        case SETUP_STATE_NETWORK:
            setup_state.state = SETUP_STATE_SECURITY;
            setup_show_security_config();
            break;
            
        case SETUP_STATE_SECURITY:
            setup_save_config();
            setup_state.state = SETUP_STATE_COMPLETE;
            setup_show_completion();
            break;
            
        case SETUP_STATE_COMPLETE:
            // Setup is complete
            break;
    }
    
    return 0;
}

char setup_wizard_prev(void) {
    switch (setup_state.state) {
        case SETUP_STATE_LANGUAGE:
            setup_state.state = SETUP_STATE_WELCOME;
            setup_wizard_start();
            break;
            
        case SETUP_STATE_KEYBOARD:
            setup_state.state = SETUP_STATE_LANGUAGE;
            setup_show_language_selection();
            break;
            
        case SETUP_STATE_USERS:
            setup_state.state = SETUP_STATE_KEYBOARD;
            setup_show_keyboard_selection();
            break;
            
        case SETUP_STATE_NETWORK:
            setup_state.state = SETUP_STATE_USERS;
            setup_show_user_management();
            break;
            
        case SETUP_STATE_SECURITY:
            setup_state.state = SETUP_STATE_NETWORK;
            setup_show_network_config();
            break;
            
        default:
            break;
    }
    
    return 0;
}

// Show language selection screen
void setup_show_language_selection(void) {
    vga_clear_screen();
    vga_set_color(0x0F);
    vga_print_at("=== Language Selection ===", 0, 0);
    vga_print_at("", 0, 1);
    
    for (int i = 0; i < 10; i++) {
        if (i < (int)(sizeof(language_names) / sizeof(language_names[0]))) {
            char line[64];
            sprintf(line, "%d. %s", i + 1, language_names[i]);
            vga_print_at(line, 0, i + 2);
        }
    }
    
    vga_print_at("", 0, 12);
    vga_print_at("Current: %s", 0, 13);
    vga_print_at("Select language [1-%d]: ", 0, 14);
    
    // Highlight current selection
    char current_line[64];
    sprintf(current_line, "> %d", setup_state.config.language + 1);
    vga_print_at(current_line, 0, 15);
}

// Show keyboard layout selection screen
void setup_show_keyboard_selection(void) {
    vga_clear_screen();
    vga_set_color(0x0F);
    vga_print_at("=== Keyboard Layout ===", 0, 0);
    vga_print_at("", 0, 1);
    
    for (int i = 0; i < 10; i++) {
        if (i < (int)(sizeof(keyboard_layout_names) / sizeof(keyboard_layout_names[0]))) {
            char line[64];
            sprintf(line, "%d. %s", i + 1, keyboard_layout_names[i]);
            vga_print_at(line, 0, i + 2);
        }
    }
    
    vga_print_at("", 0, 12);
    vga_print_at("Current: %s", 0, 13);
    vga_print_at("Select layout [1-%d]: ", 0, 14);
    
    // Highlight current selection
    char current_line[64];
    sprintf(current_line, "> %d", setup_state.config.keyboard_layout + 1);
    vga_print_at(current_line, 0, 15);
}

// Show user management screen
void setup_show_user_management(void) {
    vga_clear_screen();
    vga_set_color(0x0F);
    vga_print_at("=== User Management ===", 0, 0);
    vga_print_at("", 0, 1);
    vga_print_at("Current users:", 0, 2);
    
    for (int i = 0; i < setup_state.user_count; i++) {
        char line[64];
        sprintf(line, "  %d. %s (%s) - %s", i + 1, 
               setup_state.users[i].username,
               user_type_names[setup_state.users[i].user_type],
               setup_state.users[i].full_name);
        vga_print_at(line, 0, i + 3);
    }
    
    vga_print_at("", 0, 8);
    vga_print_at("Options:", 0, 9);
    vga_print_at("  1. Add new user", 0, 10);
    vga_print_at("  2. Modify user", 0, 11);
    vga_print_at("  3. Delete user", 0, 12);
    vga_print_at("  4. Set auto-login", 0, 13);
    vga_print_at("", 0, 14);
    vga_print_at("Select option [1-4]: ", 0, 15);
}

// Show network configuration screen
void setup_show_network_config(void) {
    vga_clear_screen();
    vga_set_color(0x0F);
    vga_print_at("=== Network Configuration ===", 0, 0);
    vga_print_at("", 0, 1);
    vga_print_at("Hostname: %s", 0, 2);
    vga_print_at(setup_state.config.hostname, 0, 2);
    vga_print_at("", 0, 3);
    vga_print_at("Network services: %s", 0, 4);
    vga_print_at(setup_state.config.network_enabled ? "Enabled" : "Disabled", 0, 4);
    vga_print_at("", 0, 5);
    vga_print_at("Options:", 0, 6);
    vga_print_at("  1. Change hostname", 0, 7);
    vga_print_at("  2. Toggle network", 0, 8);
    vga_print_at("", 0, 9);
    vga_print_at("Select option [1-2]: ", 0, 10);
}

// Show security configuration screen
void setup_show_security_config(void) {
    vga_clear_screen();
    vga_set_color(0x0F);
    vga_print_at("=== Security Configuration ===", 0, 0);
    vga_print_at("", 0, 1);
    vga_print_at("Security level: %s", 0, 2);
    
    const char* level_name;
    switch (setup_state.config.security_level) {
        case 0: level_name = "Low"; break;
        case 1: level_name = "Medium"; break;
        case 2: level_name = "High"; break;
        default: level_name = "Medium"; break;
    }
    
    vga_print_at(level_name, 0, 2);
    vga_print_at("", 0, 3);
    vga_print_at("Password required: %s", 0, 4);
    vga_print_at(setup_state.config.require_password ? "Yes" : "No", 0, 4);
    vga_print_at("", 0, 5);
    vga_print_at("Options:", 0, 6);
    vga_print_at("  1. Change security level", 0, 7);
    vga_print_at("  2. Toggle password requirement", 0, 8);
    vga_print_at("", 0, 9);
    vga_print_at("Select option [1-2]: ", 0, 10);
}

// Show setup completion screen
void setup_show_completion(void) {
    vga_clear_screen();
    vga_set_color(0x0F);
    vga_print_at("=== Setup Complete ===", 0, 0);
    vga_print_at("", 0, 1);
    vga_print_at("Demonware-OS has been configured!", 0, 2);
    vga_print_at("", 0, 3);
    vga_print_at("Users: %d", 0, 4);
    vga_print_at(setup_state.user_count, 0, 4);
    vga_print_at("", 0, 5);
    vga_print_at("Language: %s", 0, 6);
    vga_print_at(language_names[setup_state.config.language], 0, 6);
    vga_print_at("", 0, 7);
    vga_print_at("Keyboard: %s", 0, 8);
    vga_print_at(keyboard_layout_names[setup_state.config.keyboard_layout], 0, 8);
    vga_print_at("", 0, 9);
    vga_print_at("Press ENTER to start Demonware-OS...", 0, 10);
    
    setup_state.setup_complete = 1;
    setup_save_config();
}

// Handle wizard option selection
char setup_wizard_select_option(int option) {
    switch (setup_state.state) {
        case SETUP_STATE_LANGUAGE:
            if (option >= 1 && option <= (int)(sizeof(language_names) / sizeof(language_names[0]))) {
                setup_state.config.language = option - 1;
                setup_state.config.keyboard_layout = option - 1; // Match language to keyboard
            }
            setup_wizard_next();
            break;
            
        case SETUP_STATE_KEYBOARD:
            if (option >= 1 && option <= (int)(sizeof(keyboard_layout_names) / sizeof(keyboard_layout_names[0]))) {
                setup_state.config.keyboard_layout = option - 1;
            }
            setup_wizard_next();
            break;
            
        case SETUP_STATE_USERS:
            switch (option) {
                case 1: setup_create_user_wizard(); break;
                case 2: setup_modify_user_wizard(); break;
                case 3: setup_delete_user_wizard(); break;
                case 4: setup_auto_login_wizard(); break;
                default: break;
            }
            break;
            
        case SETUP_STATE_NETWORK:
            switch (option) {
                case 1: setup_change_hostname_wizard(); break;
                case 2: 
                    setup_state.config.network_enabled = !setup_state.config.network_enabled;
                    setup_show_network_config();
                    break;
                default: break;
            }
            break;
            
        case SETUP_STATE_SECURITY:
            switch (option) {
                case 1: setup_change_security_wizard(); break;
                case 2: 
                    setup_state.config.require_password = !setup_state.config.require_password;
                    setup_show_security_config();
                    break;
                default: break;
            }
            break;
            
        default:
            break;
    }
    
    return 0;
}

// User management wizards
void setup_create_user_wizard(void) {
    // Simplified user creation
    if (setup_state.user_count >= 16) {
        vga_clear_screen();
        vga_print_at("Maximum users reached!", 0, 5);
        return;
    }
    
    vga_clear_screen();
    vga_print_at("=== Create New User ===", 0, 0);
    vga_print_at("Enter username: ", 0, 2);
    // In real implementation, would get input here
    strcpy(setup_state.users[setup_state.user_count].username, "user");
    strcpy(setup_state.users[setup_state.user_count].full_name, "New User");
    setup_state.users[setup_state.user_count].user_type = USER_TYPE_USER;
    setup_state.users[setup_state.user_count].user_id = setup_state.user_count + 1;
    setup_state.users[setup_state.user_count].group_id = 1;
    setup_state.user_count++;
    
    vga_print_at("User created successfully!", 0, 4);
    vga_print_at("Press ENTER to continue...", 0, 6);
}

void setup_delete_user_wizard(void) {
    vga_clear_screen();
    vga_print_at("=== Delete User ===", 0, 0);
    vga_print_at("Enter user ID to delete: ", 0, 2);
    // In real implementation, would get input and validate
    vga_print_at("User deleted (simulated)", 0, 4);
}

void setup_modify_user_wizard(void) {
    vga_clear_screen();
    vga_print_at("=== Modify User ===", 0, 0);
    vga_print_at("Enter user ID to modify: ", 0, 2);
    // In real implementation, would get input and show current settings
    vga_print_at("User modified (simulated)", 0, 4);
}

void setup_auto_login_wizard(void) {
    vga_clear_screen();
    vga_print_at("=== Auto-Login Configuration ===", 0, 0);
    vga_print_at("Auto-login is currently: %s", 0, 2);
    vga_print_at(setup_state.current_user->auto_login ? "Enabled" : "Disabled", 0, 2);
    vga_print_at("", 0, 3);
    vga_print_at("Options:", 0, 4);
    vga_print_at("  1. Enable auto-login", 0, 5);
    vga_print_at("  2. Disable auto-login", 0, 6);
    vga_print_at("", 0, 7);
    vga_print_at("Select option [1-2]: ", 0, 8);
}

// Configuration wizards
void setup_change_hostname_wizard(void) {
    vga_clear_screen();
    vga_print_at("=== Change Hostname ===", 0, 0);
    vga_print_at("Enter new hostname: ", 0, 2);
    // In real implementation, would get input
    strcpy(setup_state.config.hostname, "demonware-os");
    vga_print_at("Hostname changed!", 0, 4);
}

void setup_change_security_wizard(void) {
    vga_clear_screen();
    vga_print_at("=== Change Security Level ===", 0, 0);
    vga_print_at("Select security level:", 0, 2);
    vga_print_at("  0. Low", 0, 3);
    vga_print_at("  1. Medium", 0, 4);
    vga_print_at("  2. High", 0, 5);
    vga_print_at("", 0, 6);
    vga_print_at("Select level [0-2]: ", 0, 7);
}

// Configuration save/load functions
char setup_save_config(void) {
    // In real implementation, would save to disk
    // For now, just return success
    setup_state.config.setup_completed = 1;
    return 0;
}

char setup_load_config(void) {
    // In real implementation, would load from disk
    // For now, just return success
    return 0;
}

// User management functions
char setup_add_user(user_profile_t* user) {
    if (setup_state.user_count >= 16) return -1;
    
    memcpy(&setup_state.users[setup_state.user_count], user, sizeof(user_profile_t));
    setup_state.user_count++;
    return 0;
}

char setup_remove_user(uint32_t user_id) {
    for (int i = 0; i < setup_state.user_count; i++) {
        if (setup_state.users[i].user_id == user_id) {
            // Shift remaining users
            for (int j = i; j < setup_state.user_count - 1; j++) {
                setup_state.users[j] = setup_state.users[j + 1];
            }
            setup_state.user_count--;
            return 0;
        }
    }
    return -1;
}

char setup_get_user(uint32_t user_id, user_profile_t* user) {
    for (int i = 0; i < setup_state.user_count; i++) {
        if (setup_state.users[i].user_id == user_id) {
            if (user) memcpy(user, &setup_state.users[i], sizeof(user_profile_t));
            return 0;
        }
    }
    return -1;
}

// Configuration functions
char setup_set_hostname(const char* hostname) {
    if (strlen(hostname) < sizeof(setup_state.config.hostname)) {
        strcpy(setup_state.config.hostname, hostname);
        return 0;
    }
    return -1;
}

char setup_set_timezone(const char* timezone) {
    if (strlen(timezone) < sizeof(setup_state.config.timezone)) {
        strcpy(setup_state.config.timezone, timezone);
        return 0;
    }
    return -1;
}

char setup_set_keyboard_layout(keyboard_layout_t layout) {
    setup_state.config.keyboard_layout = layout;
    return 0;
}

char setup_set_language(language_t lang) {
    setup_state.config.language = lang;
    return 0;
}

char setup_set_security_level(uint8_t level) {
    setup_state.config.security_level = level;
    return 0;
}

// Utility functions
const char* setup_get_keyboard_name(keyboard_layout_t layout) {
    if (layout >= 0 && layout < (int)(sizeof(keyboard_layout_names) / sizeof(keyboard_layout_names[0]))) {
        return keyboard_layout_names[layout];
    }
    return "Unknown";
}

const char* setup_get_language_name(language_t lang) {
    if (lang >= 0 && lang < (int)(sizeof(language_names) / sizeof(language_names[0]))) {
        return language_names[lang];
    }
    return "Unknown";
}

const char* setup_get_user_type_name(user_type_t type) {
    if (type >= 0 && type < 3) {
        return user_type_names[type];
    }
    return "Unknown";
}
