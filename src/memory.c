/* Demonware-OS Memory Management */
#include "types.h"

// Simple heap implementation
#define HEAP_SIZE 1024 * 1024  // 1MB heap
static uint8_t heap[HEAP_SIZE];
static size_t heap_offset = 0;

void* malloc(size_t size) {
    // Align to 8-byte boundary
    size = (size + 7) & ~7;
    
    if (heap_offset + size > HEAP_SIZE) {
        return NULL;  // Out of memory
    }
    
    void* ptr = heap + heap_offset;
    heap_offset += size;
    return ptr;
}

void free(void* ptr) {
    // Simple implementation - no actual free for now
    // In a real OS, this would implement proper memory management
    (void)ptr;
}
