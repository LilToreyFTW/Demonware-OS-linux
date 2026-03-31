/* Demonware-OS Interrupt Handling System */
#include "kernel.h"

// Interrupt function pointer type
typedef void (*interrupt_func_t)(void);

// Static interrupt handler storage
static interrupt_func_t interrupt_handlers[256];
static char interrupt_initialized = 0;

// Initialize interrupt system
char interrupt_init(void) {
    for (int i = 0; i < 256; i++) {
        interrupt_handlers[i] = NULL;
    }
    interrupt_initialized = 1;
    return SUCCESS;
}

// Set interrupt handler
char interrupt_set_handler(uint8_t interrupt_num, interrupt_func_t handler) {
    if (interrupt_num < 256 && interrupt_initialized) {
        interrupt_handlers[interrupt_num] = handler;
        return SUCCESS;
    }
    return FAIL;
}

// Generic interrupt service routine
void interrupt_service_routine(uint8_t interrupt_num) {
    if (interrupt_num < 256 && interrupt_handlers[interrupt_num] != NULL) {
        interrupt_handlers[interrupt_num]();
    }
}

// Enable interrupts
char interrupt_enable(uint8_t interrupt_num) {
    // This would be architecture-specific
    // For now, just return success
    return SUCCESS;
}

// Disable interrupts
char interrupt_disable(uint8_t interrupt_num) {
    // This would be architecture-specific
    // For now, just return success
    return SUCCESS;
}
