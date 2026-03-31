/* Demonware-OS Process Management */
#include "kernel.h"

// Sample processes for demonstration
static char demo_process_1(void) {
    // Process 1: System monitor
    return REPEAT; // Request rescheduling
}

static char demo_process_2(void) {
    // Process 2: Graphics update
    return REPEAT; // Request rescheduling
}

static char demo_process_3(void) {
    // Process 3: Input handler
    return SUCCESS; // Finished
}

static char demo_process_4(void) {
    // Process 4: Background task
    return REPEAT; // Request rescheduling
}

// Initialize demo processes
char processes_init_demo(void) {
    process_t p1 = {demo_process_1, 100, 0, "SysMonitor"};
    process_t p2 = {demo_process_2, 50, 0, "Graphics"};
    process_t p3 = {demo_process_3, 200, 0, "Input"};
    process_t p4 = {demo_process_4, 25, 0, "Background"};
    
    kernel_add_proc(p1);
    kernel_add_proc(p2);
    kernel_add_proc(p3);
    kernel_add_proc(p4);
    
    return SUCCESS;
}

// Process that prints system information
static char system_monitor_process(void) {
    // This would print system stats to graphics
    return REPEAT;
}

// Process that handles graphics updates
static char graphics_process(void) {
    // Update desktop, handle windowing
    return REPEAT;
}

// Process that handles user input
static char input_process(void) {
    // Handle keyboard/mouse input
    return SUCCESS;
}
