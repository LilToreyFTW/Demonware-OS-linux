#ifndef VIRTUALIZATION_H
#define VIRTUALIZATION_H

#include "types.h"

// Virtual machine states
typedef enum {
    VM_STATE_STOPPED,
    VM_STATE_RUNNING,
    VM_STATE_PAUSED,
    VM_STATE_SUSPENDED,
    VM_STATE_SHUTTING_DOWN,
    VM_STATE_ERROR
} vm_state_t;

// Container states
typedef enum {
    CONTAINER_STATE_STOPPED,
    CONTAINER_STATE_RUNNING,
    CONTAINER_STATE_PAUSED,
    CONTAINER_STATE_RESTARTING,
    CONTAINER_STATE_ERROR
} container_state_t;

// Hypervisor types
typedef enum {
    HYPERVISOR_TYPE_KVM,
    HYPERVISOR_TYPE_XEN,
    HYPERVISOR_TYPE_VMWARE,
    HYPERVISOR_TYPE_HYPERV,
    HYPERVISOR_TYPE_NATIVE
} hypervisor_type_t;

// Virtual machine configuration
typedef struct {
    uint32_t vm_id;                 // VM ID
    char name[64];                  // VM name
    char description[256];          // Description
    vm_state_t state;               // Current state
    
    // Hardware configuration
    uint32_t cpu_cores;             // Number of CPU cores
    uint64_t memory_mb;             // Memory in MB
    uint32_t disk_size_gb;          // Disk size in GB
    char disk_image[256];           // Disk image path
    
    // Network configuration
    char network_type[32];          // Network type (nat, bridge, host)
    char mac_address[18];           // MAC address
    char ip_address[16];            // IP address
    
    // Display configuration
    char display_type[16];          // Display type (vnc, sdl, headless)
    uint16_t vnc_port;             // VNC port
    
    // Boot configuration
    char boot_device[16];           // Boot device (cdrom, hdd, network)
    char boot_args[256];           // Boot arguments
    
    // Resource limits
    uint32_t max_cpu_usage;         // Max CPU usage percentage
    uint64_t max_memory_usage;      // Max memory usage in MB
    uint32_t max_disk_io;           // Max disk I/O in MB/s
    uint32_t max_network_io;        // Max network I/O in MB/s
    
    // Security
    uint8_t secure_boot;            // Secure boot enabled
    uint8_t encrypted_disk;         // Encrypted disk
    char encryption_key[256];       // Encryption key
    
    // Timestamps
    uint64_t created_at;            // Creation time
    uint64_t started_at;            // Start time
    uint64_t stopped_at;            // Stop time
    uint64_t total_runtime;          // Total runtime in seconds
} vm_config_t;

// Container configuration
typedef struct {
    uint32_t container_id;          // Container ID
    char name[64];                  // Container name
    char image[256];                // Container image
    container_state_t state;        // Current state
    
    // Resource limits
    uint32_t cpu_limit;             // CPU limit (percentage)
    uint64_t memory_limit_mb;       // Memory limit in MB
    uint64_t disk_limit_mb;         // Disk limit in MB
    uint32_t network_limit_mbps;    // Network limit in Mbps
    
    // Environment
    char env_vars[16][128];         // Environment variables
    uint8_t env_var_count;          // Number of environment variables
    
    // Mount points
    char mount_points[8][256];      // Mount points (source:target)
    uint8_t mount_point_count;      // Number of mount points
    
    // Network
    char network_mode[16];          // Network mode (bridge, host, none)
    char ip_address[16];            // IP address
    char hostname[64];              // Hostname
    
    // Security
    uint8_t privileged;             // Privileged mode
    uint8_t read_only;              // Read-only filesystem
    char capabilities[16][64];      // Capabilities
    uint8_t capability_count;       // Number of capabilities
    
    // Process
    char command[256];              // Command to run
    char working_dir[256];          // Working directory
    char user[32];                  // User to run as
    
    // Timestamps
    uint64_t created_at;            // Creation time
    uint64_t started_at;            // Start time
    uint64_t stopped_at;            // Stop time
    uint64_t total_runtime;          // Total runtime in seconds
} container_config_t;

// Hypervisor structure
typedef struct {
    hypervisor_type_t type;         // Hypervisor type
    char name[32];                   // Hypervisor name
    char version[16];                // Version
    uint8_t available;               // Available flag
    uint8_t initialized;             // Initialized flag
    
    // Capabilities
    uint8_t supports_nested_virt;    // Nested virtualization
    uint8_t supports_hardware_assist; // Hardware acceleration
    uint8_t supports_live_migration; // Live migration
    uint8_t supports_snapshots;      // Snapshots
    uint8_t supports_templates;     // Templates
    
    // Resource limits
    uint32_t max_vms;                // Maximum VMs
    uint32_t max_containers;         // Maximum containers
    uint64_t total_memory_mb;        // Total memory available
    uint32_t total_cpu_cores;        // Total CPU cores available
} hypervisor_t;

// VM statistics
typedef struct {
    uint32_t vm_id;                 // VM ID
    float cpu_usage;                // CPU usage percentage
    uint64_t memory_usage_mb;       // Memory usage in MB
    uint32_t disk_io_read_mbps;     // Disk read in MB/s
    uint32_t disk_io_write_mbps;    // Disk write in MB/s
    uint32_t network_io_rx_mbps;    // Network receive in MB/s
    uint32_t network_io_tx_mbps;    // Network transmit in MB/s
    uint64_t uptime_seconds;        // Uptime in seconds
    uint32_t process_count;         // Number of processes
} vm_stats_t;

// Container statistics
typedef struct {
    uint32_t container_id;          // Container ID
    float cpu_usage;                // CPU usage percentage
    uint64_t memory_usage_mb;       // Memory usage in MB
    uint64_t disk_usage_mb;         // Disk usage in MB
    uint32_t network_io_rx_mbps;    // Network receive in MB/s
    uint32_t network_io_tx_mbps;    // Network transmit in MB/s
    uint64_t uptime_seconds;        // Uptime in seconds
    uint32_t process_count;         // Number of processes
} container_stats_t;

// Virtualization manager
typedef struct {
    hypervisor_t hypervisor;        // Active hypervisor
    vm_config_t vms[32];            // Virtual machines
    container_config_t containers[64]; // Containers
    uint8_t vm_count;               // Number of VMs
    uint8_t container_count;         // Number of containers
    uint8_t initialized;             // Initialization flag
} virtualization_manager_t;

// Function declarations
uint8_t virtualization_init(void);
uint8_t hypervisor_detect(void);
uint8_t hypervisor_initialize(hypervisor_type_t type);

// Virtual machine management
uint32_t vm_create(const vm_config_t* config);
uint8_t vm_delete(uint32_t vm_id);
uint8_t vm_start(uint32_t vm_id);
uint8_t vm_stop(uint32_t vm_id);
uint8_t vm_pause(uint32_t vm_id);
uint8_t vm_resume(uint32_t vm_id);
uint8_t vm_restart(uint32_t vm_id);
uint8_t vm_suspend(uint32_t vm_id);
uint8_t vm_migrate(uint32_t vm_id, const char* target_host);
vm_config_t* vm_get_by_id(uint32_t vm_id);
uint8_t vm_list_all(vm_config_t** vms, uint32_t* count);
uint8_t vm_get_stats(uint32_t vm_id, vm_stats_t* stats);

// Container management
uint32_t container_create(const container_config_t* config);
uint8_t container_delete(uint32_t container_id);
uint8_t container_start(uint32_t container_id);
uint8_t container_stop(uint32_t container_id);
uint8_t container_pause(uint32_t container_id);
uint8_t container_resume(uint32_t container_id);
uint8_t container_restart(uint32_t container_id);
container_config_t* container_get_by_id(uint32_t container_id);
uint8_t container_list_all(container_config_t** containers, uint32_t* count);
uint8_t container_get_stats(uint32_t container_id, container_stats_t* stats);

// Snapshot management
uint8_t vm_snapshot_create(uint32_t vm_id, const char* snapshot_name);
uint8_t vm_snapshot_restore(uint32_t vm_id, const char* snapshot_name);
uint8_t vm_snapshot_delete(uint32_t vm_id, const char* snapshot_name);
uint8_t vm_snapshot_list(uint32_t vm_id, char** snapshots, uint32_t* count);

// Template management
uint8_t vm_template_create(const char* template_name, const vm_config_t* base_config);
uint8_t vm_template_delete(const char* template_name);
uint8_t vm_template_list(char** templates, uint32_t* count);
uint32_t vm_create_from_template(const char* template_name, const char* vm_name);

// Network management
uint8_t vm_network_attach(uint32_t vm_id, const char* network_name);
uint8_t vm_network_detach(uint32_t vm_id, const char* network_name);
uint8_t container_network_attach(uint32_t container_id, const char* network_name);
uint8_t container_network_detach(uint32_t container_id, const char* network_name);

// Resource management
uint8_t vm_resize_memory(uint32_t vm_id, uint64_t memory_mb);
uint8_t vm_resize_cpu(uint32_t vm_id, uint32_t cpu_cores);
uint8_t vm_resize_disk(uint32_t vm_id, uint32_t disk_size_gb);
uint8_t container_resize_memory(uint32_t container_id, uint64_t memory_mb);
uint8_t container_resize_cpu(uint32_t container_id, uint32_t cpu_limit);

// Security functions
uint8_t vm_enable_secure_boot(uint32_t vm_id);
uint8_t vm_disable_secure_boot(uint32_t vm_id);
uint8_t vm_encrypt_disk(uint32_t vm_id, const char* encryption_key);
uint8_t vm_decrypt_disk(uint32_t vm_id, const char* encryption_key);
uint8_t container_set_capabilities(uint32_t container_id, const char** capabilities, uint32_t count);

// Monitoring and logging
uint8_t virtualization_get_system_stats(uint64_t* total_memory_mb, uint32_t* total_cpu_cores, 
                                       uint32_t* active_vms, uint32_t* active_containers);
uint8_t virtualization_log_event(const char* event_type, const char* details);

// Utility functions
uint8_t virtualization_check_hardware_support(void);
uint8_t virtualization_enable_nested_virtualization(void);
uint8_t virtualization_disable_nested_virtualization(void);
char* virtualization_get_hypervisor_name(void);
uint8_t virtualization_is_hypervisor_available(void);

#endif
