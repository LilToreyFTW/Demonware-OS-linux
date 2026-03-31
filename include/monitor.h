/* Demonware-OS Real-time System Monitoring Dashboard */
#ifndef MONITOR_H
#define MONITOR_H

#include "types.h"

// System metrics structure
typedef struct {
    // CPU metrics
    uint32_t cpu_usage_percent;      // CPU usage (0-100%)
    uint32_t cpu_frequency_mhz;      // CPU frequency in MHz
    uint32_t cpu_cores;             // Number of CPU cores
    uint32_t cpu_temperature;        // CPU temperature (Celsius)
    char cpu_model[64];             // CPU model string
    
    // Memory metrics
    uint32_t memory_total_mb;        // Total memory in MB
    uint32_t memory_used_mb;         // Used memory in MB
    uint32_t memory_free_mb;         // Free memory in MB
    uint32_t memory_usage_percent;   // Memory usage (0-100%)
    uint32_t memory_cache_mb;        // Memory cache size
    
    // Storage metrics
    uint32_t storage_total_gb;       // Total storage in GB
    uint32_t storage_used_gb;        // Used storage in GB
    uint32_t storage_free_gb;        // Free storage in GB
    uint32_t storage_usage_percent;  // Storage usage (0-100%)
    uint32_t storage_read_mb_s;     // Storage read speed (MB/s)
    uint32_t storage_write_mb_s;     // Storage write speed (MB/s)
    char storage_model[64];          // Storage device model
    
    // Network metrics
    uint32_t network_rx_bytes_sec;    // Network receive rate (bytes/sec)
    uint32_t network_tx_bytes_sec;    // Network transmit rate (bytes/sec)
    uint32_t network_rx_packets_sec; // Network receive rate (packets/sec)
    uint32_t network_tx_packets_sec; // Network transmit rate (packets/sec)
    uint32_t network_latency_ms;      // Network latency (milliseconds)
    char network_interface[32];     // Network interface name
    
    // Process metrics
    uint32_t process_count;          // Number of running processes
    uint32_t active_processes;       // Number of active processes
    uint32_t sleeping_processes;      // Number of sleeping processes
    uint32_t zombie_processes;        // Number of zombie processes
    
    // System metrics
    uint32_t uptime_seconds;         // System uptime in seconds
    uint32_t uptime_days;            // System uptime in days
    uint32_t load_average_1min;     // 1-minute load average
    uint32_t load_average_5min;     // 5-minute load average
    uint32_t load_average_15min;    // 15-minute load average
    uint32_t context_switches_sec;   // Context switches per second
    uint32_t interrupts_per_sec;      // Interrupts per second
    uint32_t system_calls_sec;       // System calls per second
    
    // GPU metrics (if available)
    uint32_t gpu_usage_percent;       // GPU usage (0-100%)
    uint32_t gpu_memory_used_mb;      // GPU memory used (MB)
    uint32_t gpu_temperature;         // GPU temperature (Celsius)
    char gpu_model[64];              // GPU model string
    
    // Timestamps
    uint32_t last_update_time;        // Last update timestamp
    uint32_t boot_time;              // Boot timestamp
} system_metrics_t;

// Monitor display modes
typedef enum {
    MONITOR_MODE_OVERVIEW = 0,     // Overview with all metrics
    MONITOR_MODE_CPU = 1,          // CPU focused view
    MONITOR_MODE_MEMORY = 2,       // Memory focused view
    MONITOR_MODE_STORAGE = 3,      // Storage focused view
    MONITOR_MODE_NETWORK = 4,       // Network focused view
    MONITOR_MODE_PROCESSES = 5,     // Process focused view
    MONITOR_MODE_PERFORMANCE = 6    // Performance graphs view
} monitor_mode_t;

// Monitor state structure
typedef struct {
    system_metrics_t metrics;          // Current system metrics
    monitor_mode_t current_mode;      // Current display mode
    uint8_t auto_refresh;             // Auto-refresh enabled
    uint32_t refresh_interval_ms;      // Refresh interval in milliseconds
    uint8_t show_graphs;            // Show graphs enabled
    uint8_t running;                 // Monitor is running
    uint32_t screen_x;               // Screen position X
    uint32_t screen_y;               // Screen position Y
    uint32_t scroll_offset;           // Scroll offset for lists
} monitor_state_t;

// Monitoring functions
char monitor_init(void);
char monitor_start(void);
char monitor_stop(void);
char monitor_update_metrics(void);
char monitor_display(void);
char monitor_set_mode(monitor_mode_t mode);
char monitor_refresh(void);
char monitor_handle_input(uint8_t input);
char monitor_show_overview(void);
char monitor_show_cpu_details(void);
char monitor_show_memory_details(void);
char monitor_show_storage_details(void);
char monitor_show_network_details(void);
char monitor_show_processes_list(void);
char monitor_show_performance_graphs(void);

// Metric collection functions
char monitor_collect_cpu_metrics(void);
char monitor_collect_memory_metrics(void);
char monitor_collect_storage_metrics(void);
char monitor_collect_network_metrics(void);
char monitor_collect_process_metrics(void);
char monitor_collect_gpu_metrics(void);

// Display functions
char monitor_draw_progress_bar(uint32_t x, uint32_t y, uint32_t width, uint32_t percent, uint8_t color);
char monitor_draw_graph(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t* data, uint32_t data_points);
char monitor_draw_text_box(uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* title);
char monitor_clear_area(uint32_t x, uint32_t y, uint32_t width, uint32_t height);

// Utility functions
const char* monitor_format_size(uint64_t bytes, char* buffer, size_t buffer_size);
const char* monitor_format_rate(uint32_t rate, char* buffer, size_t buffer_size);
const char* monitor_get_mode_name(monitor_mode_t mode);
uint32_t monitor_calculate_percentage(uint32_t used, uint32_t total);

#endif // MONITOR_H
