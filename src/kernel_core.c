/* Demonware-OS Kernel Core Implementation */
#include "kernel.h"
#include "graphics.h"

// Kernel internal variables
static process_t pool[POOL_SIZE];
static char start = 0;
static char end = 0;
static char current_process = 0;

// Initialize kernel
char kernel_init(void) {
    start = 0;
    end = 0;
    current_process = 0;
    return SUCCESS;
}

// Add process to pool using circular buffer
char kernel_add_proc(process_t new_proc) {
    // Check if there is space in pool
    if (((end + 1) % POOL_SIZE) != start) {
        pool[end] = new_proc;
        end = (end + 1) % POOL_SIZE;
        return SUCCESS;
    }
    return FAIL;
}

// Find next process to execute based on start counter
static char find_next_process(void) {
    char next = start;
    char i = (start + 1) % POOL_SIZE;
    
    while (i != end) {
        if (pool[i].start < pool[next].start) {
            next = i;
        }
        i = (i + 1) % POOL_SIZE;
    }
    
    return next;
}

// Main kernel loop with cooperative scheduling
void kernel_loop(void) {
    for (;;) {
        if (start != end) {
            // Find process with smallest start counter
            char next = find_next_process();
            
            // Execute the process
            char result = pool[next].function();
            
            // Check if process wants to be rescheduled
            if (result == REPEAT) {
                // Reschedule process
                kernel_add_proc(pool[next]);
            }
            
            // Move to next process
            start = (start + 1) % POOL_SIZE;
            
            // Small delay for cooperative multitasking
            for (volatile int i = 0; i < 1000; i++);
        }
    }
}

// Kernel clock function - decrement start counters
void kernel_clock(void) {
    char i = start;
    while (i != end) {
        if (pool[i].start > 0) {
            pool[i].start--;
        }
        i = (i + 1) % POOL_SIZE;
    }
}
