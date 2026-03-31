#ifndef MULTIUSER_H
#define MULTIUSER_H

#include "types.h"

// User account types
typedef enum {
    USER_TYPE_ROOT,
    USER_TYPE_ADMIN,
    USER_TYPE_STANDARD,
    USER_TYPE_GUEST
} user_type_t;

// User account status
typedef enum {
    USER_STATUS_ACTIVE,
    USER_STATUS_DISABLED,
    USER_STATUS_LOCKED,
    USER_STATUS_SUSPENDED
} user_status_t;

// Session states
typedef enum {
    SESSION_STATE_NONE,
    SESSION_STATE_LOGIN,
    SESSION_STATE_AUTHENTICATED,
    SESSION_STATE_ACTIVE,
    SESSION_STATE_LOCKED
} session_state_t;

// Permission flags
typedef enum {
    PERM_READ = 0x001,
    PERM_WRITE = 0x002,
    PERM_EXECUTE = 0x004,
    PERM_DELETE = 0x008,
    PERM_CREATE = 0x010,
    PERM_MODIFY = 0x020,
    PERM_ADMIN = 0x040,
    PERM_SYSTEM = 0x080,
    PERM_NETWORK = 0x100,
    PERM_HARDWARE = 0x200,
    PERM_ALL = 0xFFF
} permission_flags_t;

// User account structure
typedef struct {
    uint32_t uid;                    // User ID
    char username[32];               // Username
    char full_name[64];              // Full name
    char password_hash[64];         // Password hash
    char home_directory[256];        // Home directory path
    char shell[64];                  // Default shell
    user_type_t type;                // User type
    user_status_t status;            // Account status
    uint32_t permissions;           // Permission flags
    uint32_t gid;                    // Primary group ID
    uint32_t login_count;            // Login count
    uint64_t last_login;             // Last login timestamp
    uint64_t created_at;             // Account creation time
    uint64_t password_changed;       // Password last changed
    uint8_t password_expired;        // Password expiration flag
    uint8_t require_password_change; // Force password change
} user_account_t;

// Group structure
typedef struct {
    uint32_t gid;                    // Group ID
    char groupname[32];              // Group name
    char description[128];            // Group description
    uint32_t permissions;           // Group permissions
    uint32_t member_count;           // Number of members
    uint32_t members[16];            // Member user IDs
} group_t;

// Session structure
typedef struct {
    uint32_t session_id;             // Session ID
    uint32_t uid;                    // User ID
    uint32_t gid;                    // Group ID
    session_state_t state;           // Session state
    char terminal[64];               // Terminal name
    char ip_address[16];             // Remote IP (for network sessions)
    uint64_t login_time;             // Login timestamp
    uint64_t last_activity;          // Last activity timestamp
    uint32_t process_count;          // Number of processes
    uint8_t active;                  // Session active flag
} user_session_t;

// Login attempt structure
typedef struct {
    char username[32];               // Username
    char password[64];               // Password
    char terminal[64];               // Terminal
    char ip_address[16];             // IP address
    uint64_t timestamp;              // Attempt timestamp
    uint8_t success;                 // Success flag
    uint8_t failure_reason;          // Failure reason code
} login_attempt_t;

// Authentication methods
typedef enum {
    AUTH_PASSWORD,
    AUTH_KEY,
    AUTH_BIOMETRIC,
    AUTH_TWO_FACTOR,
    AUTH_SMARTCARD
} auth_method_t;

// Login manager state
typedef struct {
    uint8_t current_user;            // Current logged-in user index
    uint8_t current_session;         // Current session index
    uint8_t login_attempts;          // Failed login attempts
    uint8_t max_attempts;            // Max allowed attempts
    uint8_t lockout_time;            // Lockout duration in minutes
    uint64_t lockout_until;          // Lockout expiration
    uint8_t require_auth;            // Authentication required
} login_manager_t;

// Function declarations
uint8_t multiuser_init(void);
uint8_t login_manager_init(void);

// User management
uint8_t user_create(const char* username, const char* password, user_type_t type);
uint8_t user_delete(uint32_t uid);
uint8_t user_modify(uint32_t uid, const char* field, const void* value);
user_account_t* user_get_by_uid(uint32_t uid);
user_account_t* user_get_by_name(const char* username);
uint8_t user_set_password(uint32_t uid, const char* old_password, const char* new_password);
uint8_t user_check_password(uint32_t uid, const char* password);
uint8_t user_list_all(user_account_t** users, uint32_t* count);

// Group management
uint8_t group_create(const char* groupname, const char* description);
uint8_t group_delete(uint32_t gid);
uint8_t group_add_member(uint32_t gid, uint32_t uid);
uint8_t group_remove_member(uint32_t gid, uint32_t uid);
group_t* group_get_by_gid(uint32_t gid);
group_t* group_get_by_name(const char* groupname);
uint8_t group_list_all(group_t** groups, uint32_t* count);

// Session management
uint32_t session_create(uint32_t uid, const char* terminal, const char* ip_address);
uint8_t session_destroy(uint32_t session_id);
uint8_t session_switch(uint32_t session_id);
user_session_t* session_get_current(void);
user_session_t* session_get_by_id(uint32_t session_id);
uint8_t session_list_all(user_session_t** sessions, uint32_t* count);
uint8_t session_update_activity(uint32_t session_id);

// Authentication and login
uint8_t login_attempt(const char* username, const char* password, const char* terminal, const char* ip_address);
uint8_t login_verify_password(const char* username, const char* password);
uint8_t login_verify_two_factor(uint32_t uid, const char* code);
uint8_t login_logout(uint32_t session_id);
uint8_t login_lock_screen(void);
uint8_t login_unlock_screen(const char* password);

// Permission system
uint8_t permission_check(uint32_t uid, const char* resource, permission_flags_t required);
uint8_t permission_grant(uint32_t uid, const char* resource, permission_flags_t permissions);
uint8_t permission_revoke(uint32_t uid, const char* resource, permission_flags_t permissions);
uint8_t permission_set_file_owner(const char* path, uint32_t uid, uint32_t gid);
uint8_t permission_set_file_mode(const char* path, uint32_t mode);

// User switching
uint8_t user_switch(uint32_t target_uid, const char* password);
uint8_t user_switch_back(void);
uint8_t user_switch_list_available(user_account_t** users, uint32_t* count);

// Security functions
uint8_t security_check_login_attempts(const char* ip_address);
uint8_t security_lock_account(uint32_t uid);
uint8_t security_unlock_account(uint32_t uid);
uint8_t security_log_login_attempt(const login_attempt_t* attempt);
uint8_t security_detect_brute_force(const char* ip_address);

// Utility functions
uint32_t multiuser_get_current_uid(void);
uint32_t multiuser_get_current_gid(void);
uint8_t multiuser_is_root(void);
uint8_t multiuser_is_admin(void);
char* multiuser_get_current_username(void);
char* multiuser_get_current_home(void);

// Password utilities
uint8_t password_hash(const char* password, char* hash);
uint8_t password_verify(const char* password, const char* hash);
uint8_t password_generate_salt(char* salt, uint32_t length);
uint8_t password_check_strength(const char* password);
uint8_t password_generate_secure(char* password, uint32_t length);

#endif
