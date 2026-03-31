/* Demonware-OS Kernel Header */
#ifndef KERNEL_H
#define KERNEL_H

#include "types.h"

// Process return codes
#define SUCCESS 0
#define FAIL 1
#define REPEAT 2

// Process pool size
#define POOL_SIZE 16

// Function pointer types
typedef char(*process_func_t)(void);

// Process structure
typedef struct {
    process_func_t function;
    int period;
    int start;
    char name[16];
} process_t;

// Kernel core functions
char kernel_init(void);
char kernel_add_proc(process_t new_proc);
void kernel_loop(void);
void kernel_shutdown(void);
void kernel_restart(void);
void kernel_power_off(void);
void kernel_reboot(void);
void kernel_clock(void);
char driver_controller_init(void);
char driver_load(char drv_id);
char driver_call(char drv_id, char func_id, void* parameters);
char processes_init_demo(void);
char interrupt_init(void);

// Include security system
#include "security.h"

// Real-time monitoring statistics
typedef struct {
    uint32_t cpu_usage_percent;
    uint32_t memory_usage_mb;
    uint32_t active_processes;
    uint32_t context_switches_per_sec;
    uint32_t interrupt_rate;
    uint32_t uptime_seconds;
} rt_stats_t;

// Hardware detection functions
char hw_detect_init(void);
void hw_detect_ram(void);
void hw_detect_storage(void);
void hw_print_ram_info(void);
void hw_print_storage_info(void);

// Real-time monitoring functions
char rt_monitor_init(void);
void rt_monitor_update(void);
rt_stats_t* rt_monitor_get_stats(void);
char rt_monitor_check_constraints(void);

// Driver system
typedef char(*driver_func_t)(void*);
typedef struct {
    char drv_id;
    driver_func_t functions[4]; // Array of function pointers
    driver_func_t drv_init;
} driver_t;

typedef driver_t* (*get_driver_func_t)(void);

// Driver IDs
enum {
    DRV_TIMER = 0,
    DRV_GRAPHICS = 1,
    DRV_KEYBOARD = 2,
    DRV_CONSOLE = 3,
    DRV_END = 4
};

#endif // KERNEL_H
