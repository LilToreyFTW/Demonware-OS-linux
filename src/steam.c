#include "steam.h"
#include "graphics.h"
#include "fs.h"
#include <string.h>

// Global Steam client instance
static steam_client_t steam_client;

// Initialize Steam client
uint8_t steam_init(void) {
    // Clear client structure
    memset(&steam_client, 0, sizeof(steam_client));
    
    // Load configuration
    if (!steam_load_config()) {
        // Set default configuration
        strcpy(steam_client.config.username, "DemonwareUser");
        steam_client.config.auto_login = 1;
        steam_client.config.start_minimized = 0;
        steam_client.config.enable_notifications = 1;
        steam_client.config.enable_in_game_overlay = 1;
        steam_client.config.enable_cloud_sync = 1;
        steam_client.config.hardware_acceleration = 1;
        strcpy(steam_client.config.install_path, "/opt/steam");
        strcpy(steam_client.config.library_path, "/home/user/.steam/steamapps");
        steam_client.config.download_speed_limit = 0; // No limit
        steam_client.config.upload_speed_limit = 0; // No limit
    }
    
    // Create Steam directories
    fs_mkdir("/opt", 0755);
    fs_mkdir("/opt/steam", 0755);
    fs_mkdir("/home", 0755);
    fs_mkdir("/home/user", 0755);
    fs_mkdir("/home/user/.steam", 0755);
    fs_mkdir("/home/user/.steam/steamapps", 0755);
    
    // Initialize game library with default games
    steam_refresh_library();
    
    // Set up system integration
    steam_create_desktop_shortcuts();
    steam_set_file_associations();
    steam_enable_system_tray();
    
    steam_client.initialized = 1;
    
    return 1; // Success
}

// Shutdown Steam client
uint8_t steam_shutdown(void) {
    if (!steam_client.initialized) {
        return 0;
    }
    
    // Save configuration
    steam_save_config();
    
    // Hide system tray
    steam_hide_system_tray();
    
    // Clear client
    memset(&steam_client, 0, sizeof(steam_client));
    
    return 1; // Success
}

// Login to Steam
uint8_t steam_login(const char* username, const char* password) {
    if (!steam_client.initialized) {
        return 0;
    }
    
    // Simulate login process
    strcpy(steam_client.config.username, username);
    
    // Set up user profile
    steam_client.current_user.steam_id = 76561198000000000ULL; // Demo Steam ID
    strcpy(steam_client.current_user.persona_name, username);
    strcpy(steam_client.current_user.persona_state, "Online");
    steam_client.current_user.level = 25;
    steam_client.current_user.badges_count = 15;
    steam_client.current_user.games_count = steam_client.games_count;
    steam_client.current_user.playtime_total = 123456; // Hours
    steam_client.current_user.playtime_2weeks = 120; // Hours
    
    steam_client.logged_in = 1;
    steam_client.current_state = STEAM_STATE_ONLINE;
    
    return 1; // Success
}

// Logout from Steam
uint8_t steam_logout(void) {
    if (!steam_client.logged_in) {
        return 0;
    }
    
    steam_client.logged_in = 0;
    steam_client.current_state = STEAM_STATE_OFFLINE;
    
    // Clear user profile
    memset(&steam_client.current_user, 0, sizeof(steam_client.current_user));
    
    return 1; // Success
}

// Connect to Steam servers
uint8_t steam_connect(void) {
    if (!steam_client.logged_in) {
        return 0;
    }
    
    steam_client.current_state = STEAM_STATE_CONNECTING;
    
    // Simulate connection process
    // In real implementation, would connect to Steam servers
    
    steam_client.current_state = STEAM_STATE_ONLINE;
    
    return 1; // Success
}

// Disconnect from Steam servers
uint8_t steam_disconnect(void) {
    if (steam_client.current_state == STEAM_STATE_OFFLINE) {
        return 0;
    }
    
    steam_client.current_state = STEAM_STATE_OFFLINE;
    
    return 1; // Success
}

// Refresh game library
uint8_t steam_refresh_library(void) {
    // Add some default games to the library
    steam_client.games_count = 0;
    
    // Add popular Steam games
    steam_game_t game;
    
    // Counter-Strike 2
    memset(&game, 0, sizeof(game));
    game.app_id = 730;
    strcpy(game.name, "Counter-Strike 2");
    strcpy(game.developer, "Valve");
    strcpy(game.publisher, "Valve");
    game.size_bytes = 15000000000ULL; // 15GB
    strcpy(game.install_dir, "Counter-Strike 2");
    game.playtime_forever = 50000; // Hours
    game.playtime_last_2weeks = 25; // Hours
    game.is_installed = 1;
    game.is_favorite = 1;
    steam_client.games[steam_client.games_count++] = game;
    
    // Dota 2
    memset(&game, 0, sizeof(game));
    game.app_id = 570;
    strcpy(game.name, "Dota 2");
    strcpy(game.developer, "Valve");
    strcpy(game.publisher, "Valve");
    game.size_bytes = 8000000000ULL; // 8GB
    strcpy(game.install_dir, "Dota 2");
    game.playtime_forever = 100000; // Hours
    game.playtime_last_2weeks = 40; // Hours
    game.is_installed = 1;
    steam_client.games[steam_client.games_count++] = game;
    
    // Team Fortress 2
    memset(&game, 0, sizeof(game));
    game.app_id = 440;
    strcpy(game.name, "Team Fortress 2");
    strcpy(game.developer, "Valve");
    strcpy(game.publisher, "Valve");
    game.size_bytes = 12000000000ULL; // 12GB
    strcpy(game.install_dir, "Team Fortress 2");
    game.playtime_forever = 75000; // Hours
    game.playtime_last_2weeks = 30; // Hours
    game.is_installed = 1;
    game.is_favorite = 1;
    steam_client.games[steam_client.games_count++] = game;
    
    // Half-Life 2
    memset(&game, 0, sizeof(game));
    game.app_id = 220;
    strcpy(game.name, "Half-Life 2");
    strcpy(game.developer, "Valve");
    strcpy(game.publisher, "Valve");
    game.size_bytes = 4500000000ULL; // 4.5GB
    strcpy(game.install_dir, "Half-Life 2");
    game.playtime_forever = 25000; // Hours
    game.playtime_last_2weeks = 5; // Hours
    game.is_installed = 1;
    steam_client.games[steam_client.games_count++] = game;
    
    // Portal 2
    memset(&game, 0, sizeof(game));
    game.app_id = 620;
    strcpy(game.name, "Portal 2");
    strcpy(game.developer, "Valve");
    strcpy(game.publisher, "Valve");
    game.size_bytes = 5500000000ULL; // 5.5GB
    strcpy(game.install_dir, "Portal 2");
    game.playtime_forever = 15000; // Hours
    game.playtime_last_2weeks = 10; // Hours
    game.is_installed = 1;
    steam_client.games[steam_client.games_count++] = game;
    
    // Left 4 Dead 2
    memset(&game, 0, sizeof(game));
    game.app_id = 550;
    strcpy(game.name, "Left 4 Dead 2");
    strcpy(game.developer, "Valve");
    strcpy(game.publisher, "Valve");
    game.size_bytes = 7500000000ULL; // 7.5GB
    strcpy(game.install_dir, "Left 4 Dead 2");
    game.playtime_forever = 35000; // Hours
    game.playtime_last_2weeks = 15; // Hours
    game.is_installed = 0;
    steam_client.games[steam_client.games_count++] = game;
    
    // Garry's Mod
    memset(&game, 0, sizeof(game));
    game.app_id = 4000;
    strcpy(game.name, "Garry's Mod");
    strcpy(game.developer, "Facepunch Studios");
    strcpy(game.publisher, "Facepunch Studios");
    game.size_bytes = 2000000000ULL; // 2GB
    strcpy(game.install_dir, "Garry's Mod");
    game.playtime_forever = 60000; // Hours
    game.playtime_last_2weeks = 20; // Hours
    game.is_installed = 1;
    steam_client.games[steam_client.games_count++] = game;
    
    return 1; // Success
}

// Launch a game
uint8_t steam_launch_game(uint32_t app_id) {
    steam_game_t* game = steam_get_game(app_id);
    if (!game || !game->is_installed) {
        return 0; // Game not found or not installed
    }
    
    game->is_running = 1;
    steam_client.current_state = STEAM_STATE_IN_GAME;
    
    // Simulate game launch
    // In real implementation, would execute the game executable
    
    return 1; // Success
}

// Get game by AppID
steam_game_t* steam_get_game(uint32_t app_id) {
    for (uint32_t i = 0; i < steam_client.games_count; i++) {
        if (steam_client.games[i].app_id == app_id) {
            return &steam_client.games[i];
        }
    }
    return NULL; // Not found
}

// Create desktop shortcuts
uint8_t steam_create_desktop_shortcuts(void) {
    // Create Steam desktop shortcut
    // In real implementation, would create actual desktop shortcut files
    
    steam_client.desktop_shortcuts_created = 1;
    return 1; // Success
}

// Set file associations
uint8_t steam_set_file_associations(void) {
    // Associate steam:// URLs with Steam client
    // In real implementation, would set up system file associations
    
    steam_client.file_associations_set = 1;
    return 1; // Success
}

// Enable system tray
uint8_t steam_enable_system_tray(void) {
    // Enable Steam system tray icon
    // In real implementation, would create system tray icon
    
    steam_client.system_tray_active = 1;
    return 1; // Success
}

// Show system tray
uint8_t steam_show_system_tray(void) {
    if (!steam_client.system_tray_active) {
        return 0;
    }
    
    // Show Steam system tray icon
    // In real implementation, would show system tray icon
    
    return 1; // Success
}

// Hide system tray
uint8_t steam_hide_system_tray(void) {
    if (!steam_client.system_tray_active) {
        return 0;
    }
    
    // Hide Steam system tray icon
    // In real implementation, would hide system tray icon
    
    return 1; // Success
}

// Load configuration
uint8_t steam_load_config(void) {
    // Load Steam configuration from file
    // In real implementation, would read config file
    
    return 1; // Success (using defaults for now)
}

// Save configuration
uint8_t steam_save_config(void) {
    // Save Steam configuration to file
    // In real implementation, would write config file
    
    return 1; // Success
}

// Check if Steam is running
uint8_t steam_is_running(void) {
    return steam_client.initialized;
}

// Check if Steam is online
uint8_t steam_is_online(void) {
    return steam_client.current_state != STEAM_STATE_OFFLINE;
}

// Get disk usage
uint64_t steam_get_disk_usage(void) {
    uint64_t total = 0;
    
    for (uint32_t i = 0; i < steam_client.games_count; i++) {
        if (steam_client.games[i].is_installed) {
            total += steam_client.games[i].size_bytes;
        }
    }
    
    return total;
}

// Get total playtime
uint64_t steam_get_total_playtime(void) {
    uint64_t total = 0;
    
    for (uint32_t i = 0; i < steam_client.games_count; i++) {
        total += steam_client.games[i].playtime_forever;
    }
    
    return total;
}

// Install a game
uint8_t steam_install_game(uint32_t app_id) {
    steam_game_t* game = steam_get_game(app_id);
    if (!game) {
        return 0; // Game not found
    }
    
    if (game->is_installed) {
        return 0; // Already installed
    }
    
    // Start download
    steam_download_t download;
    download.app_id = app_id;
    strcpy(download.name, game->name);
    download.total_bytes = game->size_bytes;
    download.downloaded_bytes = 0;
    download.download_speed = 0;
    download.is_paused = 0;
    download.is_completed = 0;
    download.cloud_status = STEAM_CLOUD_SYNCING;
    
    steam_client.downloads[steam_client.downloads_count++] = download;
    
    return 1; // Success
}

// Uninstall a game
uint8_t steam_uninstall_game(uint32_t app_id) {
    steam_game_t* game = steam_get_game(app_id);
    if (!game || !game->is_installed) {
        return 0; // Game not found or not installed
    }
    
    game->is_installed = 0;
    game->is_running = 0;
    
    return 1; // Success
}

// Open Steam store
uint8_t steam_open_store(void) {
    // Open Steam store in web browser or integrated browser
    // In real implementation, would open Steam store interface
    
    return 1; // Success
}

// Open store page for specific game
uint8_t steam_open_store_page(uint32_t app_id) {
    // Open Steam store page for specific game
    // In real implementation, would open specific game page
    
    return 1; // Success
}
