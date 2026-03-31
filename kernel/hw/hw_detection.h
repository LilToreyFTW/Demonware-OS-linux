/* Demonware-OS Hardware Detection Subsystem - RAM & Storage Focus */
#ifndef HW_DETECTION_H
#define HW_DETECTION_H

#include "../../include/types.h"

// Storage device types
typedef enum {
    STORAGE_TYPE_UNKNOWN = 0,
    STORAGE_TYPE_NVME = 1,
    STORAGE_TYPE_SATA_SSD = 2,
    STORAGE_TYPE_SATA_HDD = 3,
    STORAGE_TYPE_AHCI = 4
} storage_type_t;

// Storage device information
typedef struct {
    uint16_t vendor_id;        // PCI vendor ID
    uint16_t device_id;        // PCI device ID
    uint16_t subsystem_vendor; // Subsystem vendor ID
    uint16_t subsystem_device; // Subsystem device ID
    uint8_t bus;               // PCI bus number
    uint8_t device;            // PCI device number
    uint8_t function;          // PCI function number
    uint8_t revision;          // PCI revision
    storage_type_t type;       // Storage type
    char name[64];             // Friendly name from lookup
    uint64_t capacity_bytes;   // Estimated capacity in bytes
    uint32_t bar0_size;        // BAR0 size
    uint32_t bar1_size;        // BAR1 size
    uint32_t bar2_size;        // BAR2 size
    uint32_t bar3_size;        // BAR3 size
    uint32_t bar4_size;        // BAR4 size
    uint32_t bar5_size;        // BAR5 size
} storage_device_t;

// System hardware information - focused on RAM and storage
typedef struct {
    uint64_t total_ram_bytes;  // Total RAM in bytes (hardcoded to 3GB for development)
    storage_device_t storage_devices[8]; // Storage devices (up to 8)
    uint8_t storage_count;     // Number of storage devices detected
    uint64_t total_storage_bytes; // Total storage capacity
    uint8_t detection_complete:1; // Detection completed successfully
} system_hardware_info_t;

// Global system hardware info
extern system_hardware_info_t system_hw_info;

// Hardware detection functions
char hw_detect_init(void);
void hw_detect_ram(void);
void hw_detect_storage(void);
void hw_print_ram_info(void);
void hw_print_storage_info(void);

// Storage device lookup functions
const char* hw_get_storage_type_name(storage_type_t type);
const char* hw_get_storage_friendly_name(uint16_t vendor_id, uint16_t device_id);

#endif // HW_DETECTION_H
