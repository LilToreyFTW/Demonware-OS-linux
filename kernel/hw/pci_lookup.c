/* Demonware-OS PCI Lookup Tables */
#include "hw_detection.h"

// PCI vendor lookup table
static const struct {
    uint16_t vendor_id;
    const char* vendor_name;
} pci_vendors[] = {
    {0x10DE, "NVIDIA"},
    {0x1002, "AMD"},
    {0x8086, "Intel"},
    {0x1022, "AMD"},
    {0x1DE4, "NVIDIA"},
    {0x10DE, "NVIDIA Corporation"},
    {0x1002, "Advanced Micro Devices"},
    {0x8086, "Intel Corporation"},
};

// PCI device class lookup table
static const struct {
    uint8_t class_code;
    uint8_t subclass;
    const char* class_name;
} pci_classes[] = {
    {0x00, 0x00, "Unclassified"},
    {0x01, 0x00, "Mass Storage Controller"},
    {0x02, 0x00, "Network Controller"},
    {0x03, 0x00, "Display Controller"},
    {0x03, 0x02, "3D Controller"},
    {0x04, 0x00, "Multimedia Controller"},
    {0x05, 0x00, "Memory Controller"},
    {0x06, 0x00, "Bridge"},
    {0x07, 0x00, "Communication Controller"},
    {0x08, 0x00, "Generic System Peripheral"},
    {0x09, 0x00, "Input Device Controller"},
    {0x0A, 0x00, "Docking Station"},
    {0x0B, 0x00, "Processor"},
    {0x0C, 0x00, "Serial Bus Controller"},
    {0x0D, 0x00, "Wireless Controller"},
    {0x0E, 0x00, "Intelligent Controller"},
    {0x0F, 0x00, "Satellite Communication Controller"},
    {0x10, 0x00, "Encryption Controller"},
    {0x11, 0x00, "Signal Processing Controller"},
    {0x12, 0x00, "Processing Accelerators"},
    {0x13, 0x00, "Non-Essential Instrumentation"},
    {0x40, 0x00, "Co-processor"},
};

// Function to get vendor name from vendor ID
const char* pci_get_vendor_name(uint16_t vendor_id) {
    for (size_t i = 0; i < sizeof(pci_vendors) / sizeof(pci_vendors[0]); i++) {
        if (pci_vendors[i].vendor_id == vendor_id) {
            return pci_vendors[i].vendor_name;
        }
    }
    return "Unknown";
}

// Function to get class name from class code
const char* pci_get_class_name(uint8_t class_code, uint8_t subclass) {
    for (size_t i = 0; i < sizeof(pci_classes) / sizeof(pci_classes[0]); i++) {
        if (pci_classes[i].class_code == class_code && 
            pci_classes[i].subclass == subclass) {
            return pci_classes[i].class_name;
        }
    }
    return "Unknown";
}

// Function to check if device is a display controller
uint8_t pci_is_display_controller(uint8_t class_code, uint8_t subclass) {
    return (class_code == 0x03 && (subclass == 0x00 || subclass == 0x02));
}

// Function to check if device is NVIDIA GPU
uint8_t pci_is_nvidia_gpu(uint16_t vendor_id, uint8_t class_code, uint8_t subclass) {
    return (vendor_id == 0x10DE && pci_is_display_controller(class_code, subclass));
}

// Function to get NVIDIA GPU name from device ID (RTX 30-50 series only)
const char* pci_get_nvidia_gpu_name(uint16_t device_id, uint32_t* vram_mb) {
    // This would use the same lookup table from hw_detection.c
    // For now, return a generic response
    extern const struct {
        uint16_t device_id;
        const char* name;
        uint32_t vram_gb_approx;
    } nvidia_rtx_lookup[];
    extern const size_t nvidia_rtx_lookup_size;
    
    for (size_t i = 0; i < nvidia_rtx_lookup_size; i++) {
        if (nvidia_rtx_lookup[i].device_id == device_id) {
            *vram_mb = nvidia_rtx_lookup[i].vram_gb_approx * 1024;
            return nvidia_rtx_lookup[i].name;
        }
    }
    
    return "NVIDIA GPU (non-RTX 30-50 series)";
}
