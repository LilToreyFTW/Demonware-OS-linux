#include "multiuser.h"
#include <string.h>

// Forward declaration of sprintf (since we're in freestanding environment)
extern int sprintf(char* str, const char* format, ...);

// Global variables
static user_account_t users[64];
static group_t groups[32];
static user_session_t sessions[16];
static login_manager_t login_mgr;
static uint8_t user_count = 0;
static uint8_t group_count = 0;
static uint8_t session_count = 0;
static uint32_t next_uid = 1000;
static uint32_t next_gid = 1000;
static uint32_t next_session_id = 1;

// Initialize multi-user system
uint8_t multiuser_init(void) {
    // Clear all arrays
    memset(users, 0, sizeof(users));
    memset(groups, 0, sizeof(groups));
    memset(sessions, 0, sizeof(sessions));
    memset(&login_mgr, 0, sizeof(login_mgr));
    
    user_count = 0;
    group_count = 0;
    session_count = 0;
    
    // Initialize login manager
    login_mgr.max_attempts = 3;
    login_mgr.lockout_time = 15;
    login_mgr.require_auth = 1;
    
    // Create default groups
    group_create("root", "System administrators");
    group_create("admin", "System administrators");
    group_create("users", "Standard users");
    group_create("guest", "Guest users");
    
    // Create default users
    user_create("root", "admin123", USER_TYPE_ROOT);
    user_create("admin", "admin123", USER_TYPE_ADMIN);
    user_create("user", "password", USER_TYPE_STANDARD);
    user_create("guest", "guest", USER_TYPE_GUEST);
    
    // Add users to appropriate groups
    group_add_member(0, 0); // root in root group
    group_add_member(1, 1); // admin in admin group
    group_add_member(2, 2); // user in users group
    group_add_member(3, 3); // guest in guest group
    
    return 1; // Success
}

// Initialize login manager
uint8_t login_manager_init(void) {
    login_mgr.current_user = 0;
    login_mgr.current_session = 0;
    login_mgr.login_attempts = 0;
    login_mgr.lockout_until = 0;
    
    return 1; // Success
}

// Create a new user
uint8_t user_create(const char* username, const char* password, user_type_t type) {
    if (user_count >= 64) {
        return 0; // Maximum users reached
    }
    
    // Check if username already exists
    for (uint8_t i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return 0; // Username already exists
        }
    }
    
    user_account_t* user = &users[user_count++];
    
    // Initialize user account
    user->uid = next_uid++;
    strncpy(user->username, username, sizeof(user->username) - 1);
    user->username[sizeof(user->username) - 1] = '\0';
    
    // Set full name (same as username for now)
    strncpy(user->full_name, username, sizeof(user->full_name) - 1);
    user->full_name[sizeof(user->full_name) - 1] = '\0';
    
    // Hash password
    password_hash(password, user->password_hash);
    
    // Set home directory
    sprintf(user->home_directory, "/home/%s", username);
    
    // Set default shell
    strcpy(user->shell, "/bin/sh");
    
    // Set user type and status
    user->type = type;
    user->status = USER_STATUS_ACTIVE;
    
    // Set permissions based on user type
    switch (type) {
        case USER_TYPE_ROOT:
            user->permissions = PERM_ALL;
            user->gid = 0; // root group
            break;
        case USER_TYPE_ADMIN:
            user->permissions = PERM_READ | PERM_WRITE | PERM_EXECUTE | PERM_DELETE | 
                               PERM_CREATE | PERM_MODIFY | PERM_ADMIN | PERM_NETWORK;
            user->gid = 1; // admin group
            break;
        case USER_TYPE_STANDARD:
            user->permissions = PERM_READ | PERM_WRITE | PERM_EXECUTE;
            user->gid = 2; // users group
            break;
        case USER_TYPE_GUEST:
            user->permissions = PERM_READ | PERM_EXECUTE;
            user->gid = 3; // guest group
            break;
    }
    
    // Initialize other fields
    user->login_count = 0;
    user->last_login = 0;
    user->created_at = 1234567890; // Dummy timestamp
    user->password_changed = user->created_at;
    user->password_expired = 0;
    user->require_password_change = 0;
    
    return 1; // Success
}

// Delete a user
uint8_t user_delete(uint32_t uid) {
    for (uint8_t i = 0; i < user_count; i++) {
        if (users[i].uid == uid) {
            // Remove from all groups
            for (uint8_t g = 0; g < group_count; g++) {
                group_remove_member(groups[g].gid, uid);
            }
            
            // Remove from users array
            if (i < user_count - 1) {
                memmove(&users[i], &users[i + 1], (user_count - i - 1) * sizeof(user_account_t));
            }
            user_count--;
            return 1; // Success
        }
    }
    return 0; // User not found
}

// Get user by UID
user_account_t* user_get_by_uid(uint32_t uid) {
    for (uint8_t i = 0; i < user_count; i++) {
        if (users[i].uid == uid) {
            return &users[i];
        }
    }
    return NULL; // Not found
}

// Get user by username
user_account_t* user_get_by_name(const char* username) {
    for (uint8_t i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return &users[i];
        }
    }
    return NULL; // Not found
}

// Check user password
uint8_t user_check_password(uint32_t uid, const char* password) {
    user_account_t* user = user_get_by_uid(uid);
    if (!user) {
        return 0; // User not found
    }
    
    if (user->status != USER_STATUS_ACTIVE) {
        return 0; // Account not active
    }
    
    return password_verify(password, user->password_hash);
}

// Set user password
uint8_t user_set_password(uint32_t uid, const char* old_password, const char* new_password) {
    user_account_t* user = user_get_by_uid(uid);
    if (!user) {
        return 0; // User not found
    }
    
    // Verify old password (skip for root)
    if (user->type != USER_TYPE_ROOT && !password_verify(old_password, user->password_hash)) {
        return 0; // Old password incorrect
    }
    
    // Set new password
    password_hash(new_password, user->password_hash);
    user->password_changed = 1234567890; // Dummy timestamp
    user->password_expired = 0;
    user->require_password_change = 0;
    
    return 1; // Success
}

// Create a group
uint8_t group_create(const char* groupname, const char* description) {
    if (group_count >= 32) {
        return 0; // Maximum groups reached
    }
    
    // Check if groupname already exists
    for (uint8_t i = 0; i < group_count; i++) {
        if (strcmp(groups[i].groupname, groupname) == 0) {
            return 0; // Groupname already exists
        }
    }
    
    group_t* group = &groups[group_count++];
    
    // Initialize group
    group->gid = next_gid++;
    strncpy(group->groupname, groupname, sizeof(group->groupname) - 1);
    group->groupname[sizeof(group->groupname) - 1] = '\0';
    
    strncpy(group->description, description, sizeof(group->description) - 1);
    group->description[sizeof(group->description) - 1] = '\0';
    
    // Set default permissions
    if (strcmp(groupname, "root") == 0) {
        group->permissions = PERM_ALL;
    } else if (strcmp(groupname, "admin") == 0) {
        group->permissions = PERM_READ | PERM_WRITE | PERM_EXECUTE | PERM_DELETE | 
                           PERM_CREATE | PERM_MODIFY | PERM_ADMIN | PERM_NETWORK;
    } else if (strcmp(groupname, "users") == 0) {
        group->permissions = PERM_READ | PERM_WRITE | PERM_EXECUTE;
    } else {
        group->permissions = PERM_READ | PERM_EXECUTE;
    }
    
    group->member_count = 0;
    
    return 1; // Success
}

// Add member to group
uint8_t group_add_member(uint32_t gid, uint32_t uid) {
    group_t* group = group_get_by_gid(gid);
    if (!group) {
        return 0; // Group not found
    }
    
    if (group->member_count >= 16) {
        return 0; // Group full
    }
    
    // Check if user is already a member
    for (uint8_t i = 0; i < group->member_count; i++) {
        if (group->members[i] == uid) {
            return 0; // Already a member
        }
    }
    
    // Add user to group
    group->members[group->member_count++] = uid;
    
    return 1; // Success
}

// Remove member from group
uint8_t group_remove_member(uint32_t gid, uint32_t uid) {
    group_t* group = group_get_by_gid(gid);
    if (!group) {
        return 0; // Group not found
    }
    
    // Find and remove user
    for (uint8_t i = 0; i < group->member_count; i++) {
        if (group->members[i] == uid) {
            // Shift remaining members
            if (i < group->member_count - 1) {
                memmove(&group->members[i], &group->members[i + 1], 
                       (group->member_count - i - 1) * sizeof(uint32_t));
            }
            group->member_count--;
            return 1; // Success
        }
    }
    
    return 0; // User not found in group
}

// Get group by GID
group_t* group_get_by_gid(uint32_t gid) {
    for (uint8_t i = 0; i < group_count; i++) {
        if (groups[i].gid == gid) {
            return &groups[i];
        }
    }
    return NULL; // Not found
}

// Get group by name
group_t* group_get_by_name(const char* groupname) {
    for (uint8_t i = 0; i < group_count; i++) {
        if (strcmp(groups[i].groupname, groupname) == 0) {
            return &groups[i];
        }
    }
    return NULL; // Not found
}

// Create a session
uint32_t session_create(uint32_t uid, const char* terminal, const char* ip_address) {
    if (session_count >= 16) {
        return 0; // Maximum sessions reached
    }
    
    user_account_t* user = user_get_by_uid(uid);
    if (!user) {
        return 0; // User not found
    }
    
    user_session_t* session = &sessions[session_count++];
    
    // Initialize session
    session->session_id = next_session_id++;
    session->uid = uid;
    session->gid = user->gid;
    session->state = SESSION_STATE_AUTHENTICATED;
    
    strncpy(session->terminal, terminal, sizeof(session->terminal) - 1);
    session->terminal[sizeof(session->terminal) - 1] = '\0';
    
    strncpy(session->ip_address, ip_address, sizeof(session->ip_address) - 1);
    session->ip_address[sizeof(session->ip_address) - 1] = '\0';
    
    session->login_time = 1234567890; // Dummy timestamp
    session->last_activity = session->login_time;
    session->process_count = 0;
    session->active = 1;
    
    // Update user login count and last login
    user->login_count++;
    user->last_login = session->login_time;
    
    // Set as current session
    login_mgr.current_user = uid;
    login_mgr.current_session = session_count - 1;
    
    return session->session_id;
}

// Login attempt
uint8_t login_attempt(const char* username, const char* password, const char* terminal, const char* ip_address) {
    // Check if locked out
    if (login_mgr.lockout_until > 1234567890) { // Dummy timestamp
        return 0; // Locked out
    }
    
    user_account_t* user = user_get_by_name(username);
    if (!user) {
        login_mgr.login_attempts++;
        return 0; // User not found
    }
    
    // Check password
    if (!user_check_password(user->uid, password)) {
        login_mgr.login_attempts++;
        
        // Lock out after max attempts
        if (login_mgr.login_attempts >= login_mgr.max_attempts) {
            login_mgr.lockout_until = 1234567890 + (login_mgr.lockout_time * 60); // Dummy timestamp
        }
        
        return 0; // Password incorrect
    }
    
    // Login successful
    login_mgr.login_attempts = 0;
    login_mgr.lockout_until = 0;
    
    // Create session
    uint32_t session_id = session_create(user->uid, terminal, ip_address);
    
    return (session_id != 0) ? 1 : 0;
}

// Get current session
user_session_t* session_get_current(void) {
    if (login_mgr.current_session >= session_count) {
        return NULL;
    }
    return &sessions[login_mgr.current_session];
}

// Permission check
uint8_t permission_check(uint32_t uid, const char* resource, permission_flags_t required) {
    user_account_t* user = user_get_by_uid(uid);
    if (!user) {
        return 0; // User not found
    }
    
    // Root has all permissions
    if (user->type == USER_TYPE_ROOT) {
        return 1;
    }
    
    // Check user permissions
    if ((user->permissions & required) == required) {
        return 1;
    }
    
    // Check group permissions
    group_t* group = group_get_by_gid(user->gid);
    if (group && (group->permissions & required) == required) {
        return 1;
    }
    
    return 0; // Permission denied
}

// Switch user
uint8_t user_switch(uint32_t target_uid, const char* password) {
    user_account_t* target_user = user_get_by_uid(target_uid);
    if (!target_user) {
        return 0; // Target user not found
    }
    
    // Check password (unless switching to root as root)
    user_session_t* current_session = session_get_current();
    if (current_session) {
        user_account_t* current_user = user_get_by_uid(current_session->uid);
        if (!(current_user && current_user->type == USER_TYPE_ROOT && target_user->type == USER_TYPE_ROOT)) {
            if (!user_check_password(target_uid, password)) {
                return 0; // Password incorrect
            }
        }
    } else {
        if (!user_check_password(target_uid, password)) {
            return 0; // Password incorrect
        }
    }
    
    // Create new session
    uint32_t session_id = session_create(target_uid, "tty1", "127.0.0.1");
    
    return (session_id != 0) ? 1 : 0;
}

// Get current user ID
uint32_t multiuser_get_current_uid(void) {
    user_session_t* session = session_get_current();
    return session ? session->uid : 0;
}

// Get current username
char* multiuser_get_current_username(void) {
    user_session_t* session = session_get_current();
    if (!session) {
        return NULL;
    }
    
    user_account_t* user = user_get_by_uid(session->uid);
    return user ? user->username : NULL;
}

// Check if current user is root
uint8_t multiuser_is_root(void) {
    user_session_t* session = session_get_current();
    if (!session) {
        return 0;
    }
    
    user_account_t* user = user_get_by_uid(session->uid);
    return user ? (user->type == USER_TYPE_ROOT) : 0;
}

// Simple password hashing (for demonstration)
uint8_t password_hash(const char* password, char* hash) {
    // Very simple hash - in real implementation would use proper cryptographic hash
    uint32_t hash_value = 0;
    for (uint32_t i = 0; password[i]; i++) {
        hash_value = hash_value * 31 + password[i];
    }
    
    sprintf(hash, "%08x%08x", hash_value, hash_value ^ 0x12345678);
    
    return 1;
}

// Verify password
uint8_t password_verify(const char* password, const char* hash) {
    char computed_hash[64];
    password_hash(password, computed_hash);
    
    return (strcmp(computed_hash, hash) == 0) ? 1 : 0;
}

// List all users
uint8_t user_list_all(user_account_t** users_list, uint32_t* count) {
    *users_list = users;
    *count = user_count;
    return 1;
}

// List all groups
uint8_t group_list_all(group_t** groups_list, uint32_t* count) {
    *groups_list = groups;
    *count = group_count;
    return 1;
}

// List all sessions
uint8_t session_list_all(user_session_t** sessions_list, uint32_t* count) {
    *sessions_list = sessions;
    *count = session_count;
    return 1;
}
