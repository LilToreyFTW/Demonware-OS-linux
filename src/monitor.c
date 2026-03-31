/* Demonware-OS Real-time System Monitoring Dashboard Implementation */
#include "monitor.h"
#include "kernel.h"
#include "graphics.h"
#include "hw_detection.h"
#include "setup.h"
#include <string.h>

// Global monitor state
static monitor_state_t monitor_state;

// Initialize monitoring system
char monitor_init(void) {
    // Clear monitor state
    memset(&monitor_state, 0, sizeof(monitor_state_t));
    
    // Set initial state
    monitor_state.current_mode = MONITOR_MODE_OVERVIEW;
    monitor_state.auto_refresh = 1;
    monitor_state.refresh_interval_ms = 1000; // 1 second refresh
    monitor_state.show_graphs = 1;
    monitor_state.running = 0;
    monitor_state.screen_x = 0;
    monitor_state.screen_y = 0;
    monitor_state.scroll_offset = 0;
    
    // Initialize metrics with default values
    memset(&monitor_state.metrics, 0, sizeof(system_metrics_t));
    
    // Set boot time
    monitor_state.metrics.boot_time = 1000000000; // Simulated timestamp
    
    return 0;
}

// Start monitoring dashboard
char monitor_start(void) {
    monitor_state.running = 1;
    monitor_clear_screen();
    monitor_display();
    
    return 0;
}

// Stop monitoring dashboard
char monitor_stop(void) {
    monitor_state.running = 0;
    return 0;
}

// Update all system metrics
char monitor_update_metrics(void) {
    // Collect CPU metrics
    monitor_collect_cpu_metrics();
    
    // Collect memory metrics
    monitor_collect_memory_metrics();
    
    // Collect storage metrics
    monitor_collect_storage_metrics();
    
    // Collect network metrics
    monitor_collect_network_metrics();
    
    // Collect process metrics
    monitor_collect_process_metrics();
    
    // Collect GPU metrics (if available)
    monitor_collect_gpu_metrics();
    
    // Update timestamp
    monitor_state.metrics.last_update_time = monitor_state.metrics.last_update_time + 1;
    
    return 0;
}

// Display monitoring dashboard
char monitor_display(void) {
    if (!monitor_state.running) return 0;
    
    // Clear screen
    monitor_clear_screen();
    
    // Display header
    vga_set_color(0x0F); // White on black
    vga_print_at("=== Demonware-OS System Monitor ===", 0, 0);
    vga_print_at("", 0, 1);
    
    // Display mode-specific content
    switch (monitor_state.current_mode) {
        case MONITOR_MODE_OVERVIEW:
            monitor_show_overview();
            break;
        case MONITOR_MODE_CPU:
            monitor_show_cpu_details();
            break;
        case MONITOR_MODE_MEMORY:
            monitor_show_memory_details();
            break;
        case MONITOR_MODE_STORAGE:
            monitor_show_storage_details();
            break;
        case MONITOR_MODE_NETWORK:
            monitor_show_network_details();
            break;
        case MONITOR_MODE_PROCESSES:
            monitor_show_processes_list();
            break;
        case MONITOR_MODE_PERFORMANCE:
            monitor_show_performance_graphs();
            break;
    }
    
    // Display footer with controls
    vga_print_at("", 0, 22);
    vga_print_at("Controls: [1-6] Modes | [Q]uit | [R]efresh", 0, 23);
    vga_print_at("Current: %s", 0, 24);
    
    char mode_name[32];
    strcpy(mode_name, monitor_get_mode_name(monitor_state.current_mode));
    vga_print_at(mode_name, 10, 24);
    
    return 0;
}

// Show overview screen
char monitor_show_overview(void) {
    vga_print_at("SYSTEM OVERVIEW", 0, 3);
    vga_print_at("================", 0, 4);
    
    // CPU section
    vga_print_at("CPU:", 0, 6);
    vga_print_at("  Usage: %d%%", 0, 7);
    vga_print_at("  Model: %s", 0, 8);
    
    // Memory section
    vga_print_at("MEMORY:", 0, 10);
    vga_print_at("  Used: %d MB / %d MB (%d%%)", 0, 11);
    
    // Storage section
    vga_print_at("STORAGE:", 0, 12);
    vga_print_at("  Used: %d GB / %d GB (%d%%)", 0, 13);
    
    // Network section
    vga_print_at("NETWORK:", 0, 14);
    vga_print_at("  Status: %s", 0, 15);
    
    // Processes section
    vga_print_at("PROCESSES:", 0, 16);
    vga_print_at("  Running: %d", 0, 17);
    
    // Uptime section
    vga_print_at("UPTIME:", 0, 18);
    vga_print_at("  %d days, %02d:%02d:%02d", 0, 19);
    
    return 0;
}

// Show CPU details screen
char monitor_show_cpu_details(void) {
    vga_print_at("CPU DETAILS", 0, 3);
    vga_print_at("============", 0, 4);
    
    vga_print_at("Processor: %s", 0, 6);
    vga_print_at("Cores: %d", 0, 7);
    vga_print_at("Frequency: %d MHz", 0, 8);
    vga_print_at("Temperature: %d°C", 0, 9);
    vga_print_at("Usage: %d%%", 0, 10);
    
    // CPU usage graph (simplified)
    if (monitor_state.show_graphs) {
        monitor_draw_progress_bar(5, 12, 30, monitor_state.metrics.cpu_usage_percent, 0x02); // Green
    }
    
    return 0;
}

// Show memory details screen
char monitor_show_memory_details(void) {
    vga_print_at("MEMORY DETAILS", 0, 3);
    vga_print_at("==============", 0, 4);
    
    vga_print_at("Total: %d MB", 0, 6);
    vga_print_at("Used: %d MB", 0, 7);
    vga_print_at("Free: %d MB", 0, 8);
    vga_print_at("Cache: %d MB", 0, 9);
    vga_print_at("Usage: %d%%", 0, 10);
    
    // Memory usage graph
    if (monitor_state.show_graphs) {
        monitor_draw_progress_bar(5, 12, 30, monitor_state.metrics.memory_usage_percent, 0x01); // Blue
    }
    
    return 0;
}

// Show storage details screen
char monitor_show_storage_details(void) {
    vga_print_at("STORAGE DETAILS", 0, 3);
    vga_print_at("===============", 0, 4);
    
    vga_print_at("Device: %s", 0, 6);
    vga_print_at("Total: %d GB", 0, 7);
    vga_print_at("Used: %d GB", 0, 8);
    vga_print_at("Free: %d GB", 0, 9);
    vga_print_at("Usage: %d%%", 0, 10);
    
    vga_print_at("Read: %d MB/s", 0, 11);
    vga_print_at("Write: %d MB/s", 0, 12);
    
    return 0;
}

// Show network details screen
char monitor_show_network_details(void) {
    vga_print_at("NETWORK DETAILS", 0, 3);
    vga_print_at("==============", 0, 4);
    
    vga_print_at("Interface: %s", 0, 6);
    vga_print_at("Status: %s", 0, 7);
    vga_print_at("RX Rate: %s", 0, 8);
    vga_print_at("TX Rate: %s", 0, 9);
    vga_print_at("Latency: %d ms", 0, 10);
    
    return 0;
}

// Show processes list screen
char monitor_show_processes_list(void) {
    vga_print_at("PROCESS LIST", 0, 3);
    vga_print_at("============", 0, 4);
    
    vga_print_at("PID  NAME           STATUS    CPU%%    MEM%%", 0, 5);
    vga_print_at("---  ------------  ------    ----    ----", 0, 6);
    
    // Show first 10 processes (simplified)
    for (int i = 0; i < 10 && i < (int)monitor_state.metrics.process_count; i++) {
        vga_print_at("%-3d  %-12s     %-8s    %-3d     %-3d", 0, 7 + i, 
                   "Process", "Running", 25, 10);
    }
    
    return 0;
}

// Show performance graphs screen
char monitor_show_performance_graphs(void) {
    vga_print_at("PERFORMANCE GRAPHS", 0, 3);
    vga_print_at("==================", 0, 4);
    
    vga_print_at("CPU Usage Graph:", 0, 6);
    // Draw simple CPU graph (simplified)
    if (monitor_state.show_graphs) {
        monitor_draw_graph(5, 8, 50, (uint32_t*)&monitor_state.metrics.cpu_usage_percent, 1);
    }
    
    vga_print_at("Memory Usage Graph:", 0, 10);
    // Draw simple memory graph
    if (monitor_state.show_graphs) {
        monitor_draw_graph(5, 12, 50, (uint32_t*)&monitor_state.metrics.memory_usage_percent, 1);
    }
    
    return 0;
}

// Handle keyboard input for monitor
char monitor_handle_input(uint8_t input) {
    switch (input) {
        case '1':
            monitor_set_mode(MONITOR_MODE_OVERVIEW);
            break;
        case '2':
            monitor_set_mode(MONITOR_MODE_CPU);
            break;
        case '3':
            monitor_set_mode(MONITOR_MODE_MEMORY);
            break;
        case '4':
            monitor_set_mode(MONITOR_MODE_STORAGE);
            break;
        case '5':
            monitor_set_mode(MONITOR_MODE_NETWORK);
            break;
        case '6':
            monitor_set_mode(MONITOR_MODE_PROCESSES);
            break;
        case 'r':
        case 'R':
            monitor_refresh();
            break;
        case 'q':
        case 'Q':
            monitor_stop();
            return 1; // Exit monitor
        default:
            break;
    }
    
    return 0;
}

// Set display mode
char monitor_set_mode(monitor_mode_t mode) {
    monitor_state.current_mode = mode;
    monitor_display();
    return 0;
}

// Refresh display
char monitor_refresh(void) {
    monitor_update_metrics();
    monitor_display();
    return 0;
}

// ============================================================================
// METRIC COLLECTION FUNCTIONS
// ============================================================================

char monitor_collect_cpu_metrics(void) {
    // Simulated CPU metrics (in real implementation, would read from CPU)
    monitor_state.metrics.cpu_usage_percent = 25 + (monitor_state.metrics.last_update_time % 50); // Simulate varying usage
    monitor_state.metrics.cpu_frequency_mhz = 2400; // Simulated
    monitor_state.metrics.cpu_cores = 4; // Simulated
    monitor_state.metrics.cpu_temperature = 45 + (monitor_state.metrics.last_update_time % 20); // Simulate varying temp
    strcpy(monitor_state.metrics.cpu_model, "Demonware-OS Virtual CPU");
    
    return 0;
}

char monitor_collect_memory_metrics(void) {
    // Simulated memory metrics
    monitor_state.metrics.memory_total_mb = 3072; // 3GB
    monitor_state.metrics.memory_used_mb = 768 + (monitor_state.metrics.last_update_time % 256); // Simulate varying usage
    monitor_state.metrics.memory_free_mb = monitor_state.metrics.memory_total_mb - monitor_state.metrics.memory_used_mb;
    monitor_state.metrics.memory_usage_percent = monitor_calculate_percentage(monitor_state.metrics.memory_used_mb, monitor_state.metrics.memory_total_mb);
    monitor_state.metrics.memory_cache_mb = 128;
    
    return 0;
}

char monitor_collect_storage_metrics(void) {
    // Get storage info from hardware detection
    if (system_hw_info.storage_count > 0) {
        strcpy(monitor_state.metrics.storage_model, system_hw_info.storage_devices[0].friendly_name);
        monitor_state.metrics.storage_total_gb = 1000; // Simulated 1TB
        monitor_state.metrics.storage_used_gb = 250 + (monitor_state.metrics.last_update_time % 100); // Simulate varying usage
        monitor_state.metrics.storage_free_gb = monitor_state.metrics.storage_total_gb - monitor_state.metrics.storage_used_gb;
        monitor_state.metrics.storage_usage_percent = monitor_calculate_percentage(monitor_state.metrics.storage_used_gb, monitor_state.metrics.storage_total_gb);
        monitor_state.metrics.storage_read_mb_s = 150 + (monitor_state.metrics.last_update_time % 50); // Simulate varying speed
        monitor_state.metrics.storage_write_mb_s = 80 + (monitor_state.metrics.last_update_time % 30); // Simulate varying speed
    } else {
        strcpy(monitor_state.metrics.storage_model, "No Storage Detected");
        monitor_state.metrics.storage_total_gb = 0;
        monitor_state.metrics.storage_used_gb = 0;
        monitor_state.metrics.storage_free_gb = 0;
        monitor_state.metrics.storage_usage_percent = 0;
        monitor_state.metrics.storage_read_mb_s = 0;
        monitor_state.metrics.storage_write_mb_s = 0;
    }
    
    return 0;
}

char monitor_collect_network_metrics(void) {
    // Simulated network metrics
    monitor_state.metrics.network_rx_bytes_sec = 1024 + (monitor_state.metrics.last_update_time % 512); // Simulate varying
    monitor_state.metrics.network_tx_bytes_sec = 512 + (monitor_state.metrics.last_update_time % 256); // Simulate varying
    monitor_state.metrics.network_rx_packets_sec = 10 + (monitor_state.metrics.last_update_time % 5);
    monitor_state.metrics.network_tx_packets_sec = 5 + (monitor_state.metrics.last_update_time % 3);
    monitor_state.metrics.network_latency_ms = 15 + (monitor_state.metrics.last_update_time % 10); // Simulate varying
    strcpy(monitor_state.metrics.network_interface, "eth0");
    
    return 0;
}

char monitor_collect_process_metrics(void) {
    // Simulated process metrics
    monitor_state.metrics.process_count = 8 + (monitor_state.metrics.last_update_time % 4); // Simulate varying
    monitor_state.metrics.active_processes = monitor_state.metrics.process_count - 2;
    monitor_state.metrics.sleeping_processes = 2;
    monitor_state.metrics.zombie_processes = 0;
    
    return 0;
}

char monitor_collect_gpu_metrics(void) {
    // Simulated GPU metrics (in real implementation, would read from GPU)
    monitor_state.metrics.gpu_usage_percent = 30 + (monitor_state.metrics.last_update_time % 40); // Simulate varying
    monitor_state.metrics.gpu_memory_used_mb = 512 + (monitor_state.metrics.last_update_time % 128); // Simulate varying
    monitor_state.metrics.gpu_temperature = 50 + (monitor_state.metrics.last_update_time % 15); // Simulate varying
    strcpy(monitor_state.metrics.gpu_model, "Demonware-OS Virtual GPU");
    
    return 0;
}

// ============================================================================
// DISPLAY HELPER FUNCTIONS
// ============================================================================

char monitor_draw_progress_bar(uint32_t x, uint32_t y, uint32_t width, uint32_t percent, uint8_t color) {
    if (percent > 100) percent = 100;
    
    uint32_t filled_width = (width * percent) / 100;
    uint32_t empty_width = width - filled_width;
    
    // Draw background
    vga_set_color(0x08); // Dark gray
    for (uint32_t i = 0; i < width; i++) {
        vga_print_at(" ", x + i, y);
    }
    
    // Draw filled portion
    vga_set_color(color);
    for (uint32_t i = 0; i < filled_width; i++) {
        vga_print_at("█", x + i, y);
    }
    
    // Draw percentage text
    vga_set_color(0x0F); // White
    char percent_text[8];
    sprintf(percent_text, "%d%%", percent);
    vga_print_at(percent_text, x + width + 2, y);
    
    return 0;
}

char monitor_draw_graph(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t* data, uint32_t data_points) {
    // Simple graph drawing (simplified)
    for (uint32_t i = 0; i < width && i < data_points; i++) {
        uint32_t value = data[i % data_points];
        uint32_t graph_height = (height * value) / 100;
        
        vga_set_color(0x02); // Green
        for (uint32_t j = 0; j < graph_height; j++) {
            vga_print_at("█", x + i, y + height - j - 1);
        }
    }
    
    return 0;
}

char monitor_draw_text_box(uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* title) {
    // Draw box border
    vga_set_color(0x0F); // White
    
    // Top border
    for (uint32_t i = 0; i < width; i++) {
        vga_print_at("─", x + i, y);
    }
    
    // Side borders
    for (uint32_t i = 1; i < height - 1; i++) {
        vga_print_at("│", x, y + i);
        vga_print_at("│", x + width - 1, y + i);
    }
    
    // Bottom border
    for (uint32_t i = 0; i < width; i++) {
        vga_print_at("─", x + i, y + height - 1);
    }
    
    // Title
    if (title && strlen(title) > 0) {
        uint32_t title_len = strlen(title);
        uint32_t title_x = x + (width - title_len) / 2;
        vga_print_at(title, title_x, y);
    }
    
    return 0;
}

char monitor_clear_area(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    vga_set_color(0x00); // Black
    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            vga_print_at(" ", x + i, y + j);
        }
    }
    
    return 0;
}

char monitor_clear_screen(void) {
    vga_clear_screen();
    return 0;
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

const char* monitor_format_size(uint64_t bytes, char* buffer, size_t buffer_size) {
    if (bytes < 1024) {
        sprintf(buffer, "%llu B", bytes);
    } else if (bytes < 1024 * 1024) {
        sprintf(buffer, "%llu KB", bytes / 1024);
    } else if (bytes < 1024 * 1024 * 1024) {
        sprintf(buffer, "%llu MB", bytes / (1024 * 1024));
    } else {
        sprintf(buffer, "%llu GB", bytes / (1024 * 1024 * 1024));
    }
    return buffer;
}

const char* monitor_format_rate(uint32_t rate, char* buffer, size_t buffer_size) {
    if (rate < 1024) {
        sprintf(buffer, "%d B/s", rate);
    } else if (rate < 1024 * 1024) {
        sprintf(buffer, "%d KB/s", rate / 1024);
    } else {
        sprintf(buffer, "%d MB/s", rate / (1024 * 1024));
    }
    return buffer;
}

const char* monitor_get_mode_name(monitor_mode_t mode) {
    switch (mode) {
        case MONITOR_MODE_OVERVIEW: return "Overview";
        case MONITOR_MODE_CPU: return "CPU Details";
        case MONITOR_MODE_MEMORY: return "Memory Details";
        case MONITOR_MODE_STORAGE: return "Storage Details";
        case MONITOR_MODE_NETWORK: return "Network Details";
        case MONITOR_MODE_PROCESSES: return "Process List";
        case MONITOR_MODE_PERFORMANCE: return "Performance Graphs";
        default: return "Unknown";
    }
}

uint32_t monitor_calculate_percentage(uint32_t used, uint32_t total) {
    if (total == 0) return 0;
    return (used * 100) / total;
}
