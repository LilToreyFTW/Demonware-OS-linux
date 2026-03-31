/* Demonware-OS Security UI Implementation */
#include "security.h"
#include "graphics.h"
#include "kernel.h"

// UI State
static uint8_t security_ui_visible = 0;
static uint8_t current_tab = 0;

// Security UI colors
#define UI_COLOR_BACKGROUND (rgba_t){0x1A, 0x1A, 0x2A, 0xFF}
#define UI_COLOR_TEXT (rgba_t){0xE0, 0xE0, 0xE0, 0xFF}
#define UI_COLOR_HIGHLIGHT (rgba_t){0xFF, 0x00, 0x00, 0xFF}
#define UI_COLOR_SUCCESS (rgba_t){0x00, 0xFF, 0x00, 0xFF}
#define UI_COLOR_WARNING (rgba_t){0xFF, 0xFF, 0x00, 0xFF}
#define UI_COLOR_ERROR (rgba_t){0xFF, 0x00, 0x00, 0xFF}
#define UI_COLOR_THREAT_HIGH (rgba_t){0xFF, 0x00, 0x00, 0xFF}
#define UI_COLOR_THREAT_MEDIUM (rgba_t){0xFF, 0xFF, 0x00, 0xFF}
#define UI_COLOR_THREAT_LOW (rgba_t){0xFF, 0xFF, 0xFF, 0xFF}

// Draw security status window
static void security_draw_status_window(void) {
    if (!security_ui_visible) return;
    
    // Get protection status
    protection_status_t* status = security_get_protection_status();
    
    // Window dimensions
    uint32_t win_x = 50, win_y = 50, win_width = 700, win_height = 500;
    
    // Draw window background
    graphics_fill_rect(win_x, win_y, win_width, win_height, UI_COLOR_BACKGROUND);
    graphics_draw_rect(win_x, win_y, win_width, win_height, (rgba_t){0x00, 0x00, 0x00, 0xFF});
    
    // Title
    graphics_draw_text(win_x + 10, win_y + 10, "Demonware-OS Security Center", UI_COLOR_TEXT, 16);
    
    // Protection status
    uint32_t y_offset = 40;
    graphics_draw_text(win_x + 20, win_y + y_offset, "Real-time Protection:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->real_time_protection ? "ENABLED" : "DISABLED", 
                   status->real_time_protection ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Memory Protection:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->memory_protection ? "ENABLED" : "DISABLED",
                   status->memory_protection ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Kernel Integrity:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->kernel_integrity ? "VERIFIED" : "CHECK FAILED",
                   status->kernel_integrity ? UI_COLOR_SUCCESS : UI_COLOR_ERROR, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Anti-Tampering:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->anti_tampering ? "ACTIVE" : "INACTIVE",
                   status->anti_tampering ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Intrusion Prevention:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->intrusion_prevention ? "ACTIVE" : "INACTIVE",
                   status->intrusion_prevention ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Secure Boot:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->secure_boot ? "ENFORCED" : "DISABLED",
                   status->secure_boot ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Behavioral Analysis:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->behavior_analysis ? "ENABLED" : "DISABLED",
                   status->behavior_analysis ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "File Scanning:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->file_scanning ? "ENABLED" : "DISABLED",
                   status->file_scanning ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Network Protection:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->network_protection ? "ENABLED" : "DISABLED",
                   status->network_protection ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    y_offset += 25;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Ransomware Protection:", UI_COLOR_TEXT, 14);
    graphics_draw_text(win_x + 40, win_y + y_offset + 20, status->ransomware_protection ? "ENABLED" : "DISABLED",
                   status->ransomware_protection ? UI_COLOR_SUCCESS : UI_COLOR_WARNING, 12);
    
    // Instructions
    y_offset += 40;
    graphics_draw_text(win_x + 20, win_y + y_offset + 20, "Press TAB to switch tabs", (rgba_t){0x80, 0x80, 0x80, 0xFF}, 12);
    graphics_draw_text(win_x + 20, win_y + y_offset + 40, "Press ESC to close", (rgba_t){0x80, 0x80, 0x80, 0xFF}, 12);
}

// Draw threat history
static void security_draw_threat_history(void) {
    uint16_t count;
    security_event_t* events = security_get_events(&count);
    
    if (count == 0) {
        graphics_draw_text(100, 100, "No security events recorded", (rgba_t){0x80, 0x80, 0x80, 0xFF}, 14);
        return;
    }
    
    // Window for threat history
    uint32_t win_x = 400, win_y = 100, win_width = 600, win_height = 400;
    
    graphics_fill_rect(win_x, win_y, win_width, win_height, (rgba_t){0x20, 0x20, 0x30, 0xFF});
    graphics_draw_rect(win_x, win_y, win_width, win_height, (rgba_t){0x00, 0x00, 0x00, 0xFF});
    
    // Title
    graphics_draw_text(win_x + 10, win_y + 10, "Threat History", (rgba_t){0xFF, 0xFF, 0xFF, 0xFF}, 16);
    
    // Draw recent threats (last 10)
    uint32_t y_offset = 40;
    uint16_t start_idx = (count > 10) ? count - 10 : 0;
    
    for (uint16_t i = start_idx; i < count; i++) {
        uint16_t event_idx = count - 1 - i;
        
        // Threat color based on level
        rgba_t threat_color;
        switch (events[event_idx].level) {
            case THREAT_CRITICAL: threat_color = (rgba_t){0xFF, 0x00, 0x00, 0xFF}; break;
            case THREAT_HIGH: threat_color = (rgba_t){0xFF, 0x00, 0x00, 0xFF}; break;
            case THREAT_MEDIUM: threat_color = (rgba_t){0xFF, 0xFF, 0x00, 0xFF}; break;
            case THREAT_LOW: threat_color = (rgba_t){0xFF, 0xFF, 0xFF, 0xFF}; break;
            default: threat_color = (rgba_t){0xE0, 0xE0, 0xE0, 0xFF}; break;
        }
        
        graphics_draw_text(win_x + 20, win_y + y_offset, events[event_idx].description, threat_color, 12);
        
        // Draw threat type
        const char* threat_names[] = {"VIRUS", "TROJAN", "WORM", "RANSOMWARE", "ROOTKIT", 
                                   "BACKDOOR", "SPYWARE", "KEYLOGGER", "ADWARE", "UNKNOWN"};
        
        if (events[event_idx].type < sizeof(threat_names)/sizeof(threat_names[0])) {
            graphics_draw_text(win_x + 300, win_y + y_offset, threat_names[events[event_idx].type], threat_color, 10);
        }
        
        y_offset += 20;
        if (y_offset > win_height - 60) break;
    }
}

// Main security UI function
void security_show_main_window(void) {
    security_ui_visible = 1;
    
    // Clear screen and draw main interface
    graphics_clear_screen((rgba_t){0x1A, 0x1A, 0x2A, 0xFF});
    security_draw_status_window();
    
    // Draw tabs based on current selection
    uint32_t tab_y = 80;
    uint32_t tab_width = 120;
    
    const char* tab_names[] = {"Status", "Threat History", "Scan Options", "Advanced"};
    
    for (uint8_t i = 0; i < 4; i++) {
        rgba_t color = (current_tab == i) ? (rgba_t){0xFF, 0x00, 0x00, 0xFF} : (rgba_t){0xE0, 0xE0, 0xE0, 0xFF};
        graphics_fill_rect(50 + i * tab_width, tab_y, tab_width, 25, color);
        graphics_draw_text(55 + i * tab_width, tab_y + 8, tab_names[i], color, 14);
    }
    
    // Draw tab content based on selection
    switch (current_tab) {
        case 0: // Status tab
            security_draw_status_window();
            break;
        case 1: // Threat History
            security_draw_threat_history();
            break;
        case 2: // Scan Options
            // Draw scan options window
            break;
        case 3: // Advanced
            // Draw advanced options
            break;
    }
}

// Handle security UI input
char security_handle_input(uint8_t input) {
    switch (input) {
        case 9: // Tab key
            current_tab = (current_tab + 1) % 4;
            break;
        case 27: // Escape key
            security_ui_visible = 0;
            break;
        default:
            // Handle other keys for specific actions
            break;
    }
    
    return security_ui_visible;
}
