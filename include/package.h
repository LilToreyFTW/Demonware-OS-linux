/* Demonware-OS Package Manager */
#ifndef PACKAGE_H
#define PACKAGE_H

#include "types.h"
#include "fs.h"

// Package manager constants
#define PKG_MAX_PACKAGES 256          // Maximum packages in database
#define PKG_MAX_DEPS 16              // Maximum dependencies per package
#define PKG_MAX_FILES 128            // Maximum files per package
#define PKG_NAME_LENGTH 64           // Maximum package name length
#define PKG_DESC_LENGTH 256          // Maximum description length
#define PKG_VERSION_LENGTH 32        // Maximum version string length
#define PKG_URL_LENGTH 256          // Maximum URL length

// Package states
typedef enum {
    PKG_STATE_AVAILABLE = 0,        // Package available for installation
    PKG_STATE_INSTALLING = 1,       // Package currently being installed
    PKG_STATE_INSTALLED = 2,        // Package successfully installed
    PKG_STATE_REMOVING = 3,         // Package currently being removed
    PKG_STATE_REMOVED = 4,          // Package successfully removed
    PKG_STATE_UPDATING = 5,         // Package currently being updated
    PKG_STATE_ERROR = 6             // Package operation failed
} package_state_t;

// Package types
typedef enum {
    PKG_TYPE_SYSTEM = 0,            // System package (core)
    PKG_TYPE_APPLICATION = 1,       // Application package
    PKG_TYPE_LIBRARY = 2,          // Library package
    PKG_TYPE_DRIVER = 3,           // Driver package
    PKG_TYPE_FIRMWARE = 4,          // Firmware package
    PKG_TYPE_TOOL = 5              // Tool/utility package
} package_type_t;

// Package dependency structure
typedef struct {
    char name[PKG_NAME_LENGTH];     // Dependency package name
    char version[PKG_VERSION_LENGTH]; // Required version
    uint8_t optional;               // Optional dependency
} package_dependency_t;

// Package file structure
typedef struct {
    char path[512];                 // File path
    char checksum[64];             // File checksum (SHA-256)
    uint32_t size;                 // File size
    uint8_t is_executable;          // File is executable
    uint8_t is_config;             // File is configuration
} package_file_t;

// Package structure
typedef struct {
    char name[PKG_NAME_LENGTH];     // Package name
    char version[PKG_VERSION_LENGTH]; // Package version
    char description[PKG_DESC_LENGTH]; // Package description
    char maintainer[PKG_NAME_LENGTH]; // Package maintainer
    char url[PKG_URL_LENGTH];      // Package URL/download location
    package_type_t type;           // Package type
    package_state_t state;         // Package state
    uint32_t size;                 // Package size (bytes)
    uint32_t installed_size;       // Installed size (bytes)
    uint32_t install_time;         // Installation timestamp
    uint32_t update_time;          // Last update timestamp
    uint8_t dependency_count;      // Number of dependencies
    uint8_t file_count;             // Number of files
    package_dependency_t dependencies[PKG_MAX_DEPS]; // Dependencies
    package_file_t files[PKG_MAX_FILES]; // Package files
} package_t;

// Repository structure
typedef struct {
    char name[PKG_NAME_LENGTH];     // Repository name
    char url[PKG_URL_LENGTH];       // Repository URL
    char description[PKG_DESC_LENGTH]; // Repository description
    uint8_t enabled;                // Repository enabled
    uint8_t trusted;                // Repository trusted
    uint32_t last_sync;             // Last sync timestamp
    uint32_t package_count;         // Number of packages in repository
} package_repository_t;

// Package manager configuration
typedef struct {
    char install_root[512];         // Installation root directory
    char cache_dir[512];            // Package cache directory
    char config_dir[512];           // Configuration directory
    uint8_t auto_update;            // Auto-update enabled
    uint8_t verify_checksums;       // Verify package checksums
    uint8_t allow_unsigned;         // Allow unsigned packages
    uint8_t parallel_downloads;     // Parallel downloads enabled
    uint32_t max_downloads;         // Maximum parallel downloads
} package_config_t;

// Package manager statistics
typedef struct {
    uint32_t total_packages;        // Total packages in database
    uint32_t installed_packages;    // Installed packages
    uint32_t available_packages;     // Available packages
    uint32_t pending_updates;        // Packages with updates available
    uint64_t total_download_size;   // Total download size
    uint32_t download_count;        // Number of downloads
    uint32_t install_count;         // Number of installations
    uint32_t remove_count;          // Number of removals
} package_stats_t;

// Package manager state
typedef struct {
    package_t packages[PKG_MAX_PACKAGES]; // Package database
    package_repository_t repositories[16]; // Repository list
    package_config_t config;        // Configuration
    package_stats_t stats;          // Statistics
    uint32_t package_count;         // Number of packages
    uint32_t repository_count;      // Number of repositories
    uint8_t initialized;            // Package manager initialized
    uint8_t network_available;      // Network is available
} package_manager_t;

// Package operation result
typedef struct {
    int exit_code;                  // Operation exit code (0 = success)
    char message[512];             // Operation result message
    uint32_t bytes_downloaded;      // Bytes downloaded
    uint32_t files_installed;       // Files installed
    uint32_t files_removed;         // Files removed
    uint32_t time_taken;            // Time taken (seconds)
} package_result_t;

// Package search criteria
typedef struct {
    char name_pattern[PKG_NAME_LENGTH]; // Name pattern
    char description_pattern[PKG_DESC_LENGTH]; // Description pattern
    package_type_t type;           // Package type filter
    package_state_t state;         // Package state filter
    uint8_t installed_only;         // Only installed packages
    uint8_t available_only;         // Only available packages
} package_search_t;

// Package manager functions
char pkg_init(void);
char pkg_shutdown(void);
char pkg_load_database(void);
char pkg_save_database(void);
char pkg_sync_repositories(void);

// Package operations
char pkg_install(const char* package_name, package_result_t* result);
char pkg_remove(const char* package_name, package_result_t* result);
char pkg_update(const char* package_name, package_result_t* result);
char pkg_upgrade_all(package_result_t* result);
char pkg_search(const package_search_t* criteria, package_t** results, uint32_t* count);
char pkg_info(const char* package_name, package_t* package_info);
char pkg_list(package_t** packages, uint32_t* count);

// Repository management
char pkg_add_repository(const char* name, const char* url, const char* description);
char pkg_remove_repository(const char* name);
char pkg_enable_repository(const char* name);
char pkg_disable_repository(const char* name);
char pkg_list_repositories(package_repository_t** repos, uint32_t* count);

// Package validation
char pkg_verify_package(const char* package_name);
char pkg_verify_checksum(const char* file_path, const char* expected_checksum);
char pkg_calculate_checksum(const char* file_path, char* checksum);

// Dependency resolution
char pkg_resolve_dependencies(const char* package_name, char** missing_deps, uint32_t* count);
char pkg_check_conflicts(const char* package_name);
char pkg_get_dependency_tree(const char* package_name, package_t** tree, uint32_t* count);

// Package utilities
char pkg_download_package(const char* package_name, const char* destination);
char pkg_extract_package(const char* package_file, const char* destination);
char pkg_create_package(const char* package_name, const char* source_dir);
char pkg_sign_package(const char* package_file, const char* key_file);

// Configuration management
char pkg_set_config(const package_config_t* config);
char pkg_get_config(package_config_t* config);
char pkg_load_config(void);
char pkg_save_config(void);

// Statistics and monitoring
char pkg_get_stats(package_stats_t* stats);
char pkg_reset_stats(void);
char pkg_export_stats(const char* filename);

// Built-in packages (demonstration)
char pkg_register_builtin_packages(void);

#endif // PACKAGE_H
