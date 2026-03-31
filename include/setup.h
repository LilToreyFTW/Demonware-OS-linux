/* Demonware-OS Setup/Installation System */
#ifndef SETUP_H
#define SETUP_H

#include "types.h"
#include "fs.h"

// User profile structure
typedef struct {
    char username[64];              // User login name
    char full_name[128];           // Full display name
    char email[128];              // Email address
    char home_directory[256];       // Home directory path
    uint32_t user_id;              // Unique user ID
    uint32_t group_id;             // Primary group ID
    uint8_t user_type;              // User type (admin, user, guest)
    uint8_t keyboard_layout;         // Keyboard layout preference
    uint32_t created_time;          // Account creation time
    uint32_t last_login;             // Last login timestamp
    uint8_t auto_login;             // Auto-login enabled
    uint8_t theme_id;               // Desktop theme preference
    file_permissions_t default_perms;  // Default file permissions
} user_profile_t;

// System configuration structure
typedef struct {
    char hostname[256];             // System hostname
    char timezone[64];              // Timezone setting
    char language[32];               // System language (en, es, fr, de, etc)
    uint8_t keyboard_layout;           // Default keyboard layout
    uint8_t require_password;         // Require password for login
    uint8_t auto_start_setup;        // Auto-start setup wizard
    uint8_t security_level;          // Security level (low, medium, high)
    uint8_t network_enabled;          // Network services enabled
    uint8_t sound_enabled;            // Audio subsystem enabled
    uint32_t setup_completed;        // Setup completion timestamp
    char admin_password[64];         // Admin password hash
} system_config_t;

// Keyboard layouts
typedef enum {
    KB_LAYOUT_US = 0,
    KB_LAYOUT_UK = 1,
    KB_LAYOUT_DE = 2,
    KB_LAYOUT_FR = 3,
    KB_LAYOUT_ES = 4,
    KB_LAYOUT_IT = 5,
    KB_LAYOUT_PT = 6,
    KB_LAYOUT_NORDIC = 7,
    KB_LAYOUT_JP = 8,
    KB_LAYOUT_DVORAK = 9
} keyboard_layout_t;

// User types
typedef enum {
    USER_TYPE_GUEST = 0,
    USER_TYPE_USER = 1,
    USER_TYPE_ADMIN = 2
} user_type_t;

// Languages
typedef enum {
    LANG_ENGLISH = 0,
    LANG_SPANISH = 1,
    LANG_FRENCH = 2,
    LANG_GERMAN = 3,
    LANG_ITALIAN = 4,
    LANG_PORTUGUESE = 5,
    LANG_RUSSIAN = 6,
    LANG_CHINESE = 7,
    LANG_JAPANESE = 8,
    LANG_KOREAN = 9
} language_t;

// Setup wizard states
typedef enum {
    SETUP_STATE_WELCOME = 0,
    SETUP_STATE_LANGUAGE = 1,
    SETUP_STATE_KEYBOARD = 2,
    SETUP_STATE_USERS = 3,
    SETUP_STATE_NETWORK = 4,
    SETUP_STATE_SECURITY = 5,
    SETUP_STATE_COMPLETE = 6
} setup_state_enum_t;

// Global setup state
typedef struct {
    system_config_t config;         // System configuration
    user_profile_t current_user;       // Currently logged in user
    user_profile_t users[16];         // User database (max 16 users)
    uint8_t user_count;              // Number of users
    setup_state_enum_t state;       // Current setup wizard state
    uint8_t setup_complete;            // Setup completed flag
} setup_state_data_t;

// Setup functions
char setup_init(void);
char setup_wizard_start(void);
char setup_wizard_next(void);
char setup_wizard_prev(void);
char setup_wizard_select_option(int option);
char setup_create_user(const char* username, const char* password, user_type_t type);
char setup_login_user(const char* username, const char* password);
char setup_logout_user(void);
char setup_set_keyboard_layout(keyboard_layout_t layout);
char setup_set_language(language_t lang);
char setup_save_config(void);
char setup_load_config(void);

// User management functions
char setup_add_user(user_profile_t* user);
char setup_remove_user(uint32_t user_id);
char setup_modify_user(uint32_t user_id, user_profile_t* updated);
char setup_get_user(uint32_t user_id, user_profile_t* user);

// Configuration functions
char setup_set_hostname(const char* hostname);
char setup_set_timezone(const char* timezone);
char setup_set_security_level(uint8_t level);

// Utility functions
const char* setup_get_keyboard_name(keyboard_layout_t layout);
const char* setup_get_language_name(language_t lang);
const char* setup_get_user_type_name(user_type_t type);

#endif // SETUP_H
