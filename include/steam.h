#ifndef STEAM_H
#define STEAM_H

#include "types.h"

// Steam client states
typedef enum {
    STEAM_STATE_OFFLINE,
    STEAM_STATE_CONNECTING,
    STEAM_STATE_ONLINE,
    STEAM_STATE_IN_GAME,
    STEAM_STATE_AWAY,
    STEAM_STATE_SNOOZE
} steam_state_t;

// Steam user profile
typedef struct {
    uint64_t steam_id;
    char persona_name[64];
    char persona_state[32];
    char avatar_url[256];
    uint32_t level;
    uint32_t badges_count;
    uint32_t games_count;
    uint64_t playtime_total;
    uint64_t playtime_2weeks;
} steam_user_profile_t;

// Steam game info
typedef struct {
    uint32_t app_id;
    char name[128];
    char developer[64];
    char publisher[64];
    uint64_t size_bytes;
    char install_dir[256];
    uint64_t playtime_forever;
    uint64_t playtime_last_2weeks;
    uint8_t is_running;
    uint8_t is_installed;
    uint8_t needs_update;
    uint8_t is_favorite;
} steam_game_t;

// Steam library categories
typedef enum {
    STEAM_CATEGORY_ALL,
    STEAM_CATEGORY_FAVORITES,
    STEAM_CATEGORY_RECENTLY_PLAYED,
    STEAM_CATEGORY_FREE_TO_PLAY,
    STEAM_CATEGORY_DEMO,
    STEAM_CATEGORY_MODS,
    STEAM_CATEGORY_SOFTWARE,
    STEAM_CATEGORY_VR,
    STEAM_CATEGORY_VIDEO
} steam_category_t;

// Steam friend
typedef struct {
    uint64_t steam_id;
    char persona_name[64];
    steam_state_t state;
    char game_name[128];
    uint32_t game_app_id;
    uint8_t is_online;
    uint8_t is_in_game;
    uint8_t is_away;
} steam_friend_t;

// Steam achievement
typedef struct {
    char api_name[64];
    char display_name[128];
    char description[256];
    uint8_t achieved;
    uint64_t unlock_time;
    float global_unlock_rate;
} steam_achievement_t;

// Steam cloud sync status
typedef enum {
    STEAM_CLOUD_SYNCED,
    STEAM_CLOUD_SYNCING,
    STEAM_CLOUD_CONFLICT,
    STEAM_CLOUD_OFFLINE
} steam_cloud_status_t;

// Steam client configuration
typedef struct {
    char username[64];
    uint8_t auto_login;
    uint8_t start_minimized;
    uint8_t enable_notifications;
    uint8_t enable_in_game_overlay;
    uint8_t enable_cloud_sync;
    uint8_t hardware_acceleration;
    char install_path[256];
    char library_path[256];
    uint32_t download_speed_limit;
    uint32_t upload_speed_limit;
} steam_config_t;

// Steam download manager
typedef struct {
    uint32_t app_id;
    char name[128];
    uint64_t total_bytes;
    uint64_t downloaded_bytes;
    uint32_t download_speed;
    uint8_t is_paused;
    uint8_t is_completed;
    steam_cloud_status_t cloud_status;
} steam_download_t;

// Steam client structure
typedef struct {
    uint8_t initialized;
    uint8_t logged_in;
    steam_state_t current_state;
    steam_user_profile_t current_user;
    steam_config_t config;
    
    // Game library
    steam_game_t games[1024];
    uint32_t games_count;
    
    // Friends list
    steam_friend_t friends[256];
    uint32_t friends_count;
    
    // Active downloads
    steam_download_t downloads[16];
    uint32_t downloads_count;
    
    // System integration
    uint8_t desktop_shortcuts_created;
    uint8_t file_associations_set;
    uint8_t system_tray_active;
} steam_client_t;

// Function declarations
uint8_t steam_init(void);
uint8_t steam_shutdown(void);
uint8_t steam_login(const char* username, const char* password);
uint8_t steam_logout(void);
uint8_t steam_connect(void);
uint8_t steam_disconnect(void);

// User management
uint8_t steam_get_user_profile(steam_user_profile_t* profile);
uint8_t steam_update_user_status(steam_state_t state);
uint8_t steam_set_persona_name(const char* name);

// Game library management
uint8_t steam_refresh_library(void);
steam_game_t* steam_get_game(uint32_t app_id);
uint8_t steam_launch_game(uint32_t app_id);
uint8_t steam_install_game(uint32_t app_id);
uint8_t steam_uninstall_game(uint32_t app_id);
uint8_t steam_update_game(uint32_t app_id);
uint8_t steam_verify_game_integrity(uint32_t app_id);

// Friends management
uint8_t steam_refresh_friends(void);
steam_friend_t* steam_get_friend(uint64_t steam_id);
uint8_t steam_invite_friend_to_game(uint64_t steam_id, uint32_t app_id);
uint8_t steam_join_friend_game(uint64_t steam_id);

// Achievements
uint8_t steam_get_achievements(uint32_t app_id, steam_achievement_t** achievements, uint32_t* count);
uint8_t steam_unlock_achievement(uint32_t app_id, const char* achievement_name);
uint8_t steam_set_achievement_progress(uint32_t app_id, const char* achievement_name, float progress);

// Cloud sync
uint8_t steam_enable_cloud_sync(uint32_t app_id);
uint8_t steam_sync_cloud_data(uint32_t app_id);
steam_cloud_status_t steam_get_cloud_status(uint32_t app_id);

// Downloads
uint8_t steam_start_download(uint32_t app_id);
uint8_t steam_pause_download(uint32_t app_id);
uint8_t steam_resume_download(uint32_t app_id);
uint8_t steam_cancel_download(uint32_t app_id);

// System integration
uint8_t steam_create_desktop_shortcuts(void);
uint8_t steam_set_file_associations(void);
uint8_t steam_enable_system_tray(void);
uint8_t steam_show_system_tray(void);
uint8_t steam_hide_system_tray(void);

// Overlay
uint8_t steam_enable_overlay(void);
uint8_t steam_disable_overlay(void);
uint8_t steam_show_overlay(void);
uint8_t steam_hide_overlay(void);
uint8_t steam_is_overlay_active(void);

// Store integration
uint8_t steam_open_store(void);
uint8_t steam_open_store_page(uint32_t app_id);
uint8_t steam_search_store(const char* query);
uint8_t steam_open_community(uint32_t app_id);

// Settings
uint8_t steam_load_config(void);
uint8_t steam_save_config(void);
uint8_t steam_set_config_option(const char* option, const void* value);
uint8_t steam_get_config_option(const char* option, void* value);

// Utility functions
uint8_t steam_is_running(void);
uint8_t steam_is_online(void);
uint64_t steam_get_disk_usage(void);
uint32_t steam_get_active_downloads_count(void);
uint64_t steam_get_total_playtime(void);

#endif
