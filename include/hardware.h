/* Demonware-OS Hardware Detection System */
#ifndef HARDWARE_H
#define HARDWARE_H

#include "types.h"

// CPU features
typedef struct {
    uint8_t fpu;       // Floating Point Unit
    uint8_t mmx;       // MMX instructions
    uint8_t sse;       // SSE instructions
    uint8_t sse2;      // SSE2 instructions
    uint8_t sse3;      // SSE3 instructions
    uint8_t avx;       // AVX instructions
    uint8_t avx2;      // AVX2 instructions
} cpu_features_t;

// CPU information
typedef struct {
    char vendor[13];           // CPU vendor string
    char brand[49];            // CPU brand string
    uint8_t stepping;          // Stepping
    uint8_t model;             // Model
    uint8_t family;            // Family
    uint8_t type;              // Type
    uint8_t ext_model;         // Extended model
    uint8_t ext_family;        // Extended family
    uint32_t frequency_mhz;     // CPU frequency in MHz
    cpu_features_t features;   // CPU features
} cpu_info_t;

// Memory types
typedef enum {
    MEMORY_TYPE_DDR = 0,
    MEMORY_TYPE_DDR2 = 1,
    MEMORY_TYPE_DDR3 = 2,
    MEMORY_TYPE_DDR4 = 3,
    MEMORY_TYPE_DDR5 = 4
} memory_type_t;

// Memory information
typedef struct {
    uint32_t total_kb;         // Total memory in KB
    uint32_t available_kb;     // Available memory in KB
    memory_type_t type;        // Memory type
    uint32_t speed_mhz;        // Memory speed in MHz
} memory_info_t;

// Storage device types
typedef enum {
    STORAGE_TYPE_HDD = 0,
    STORAGE_TYPE_SSD = 1,
    STORAGE_TYPE_NVME = 2,
    STORAGE_TYPE_USB = 3,
    STORAGE_TYPE_OPTICAL = 4
} storage_type_t;

// Storage interfaces
typedef enum {
    STORAGE_INTERFACE_IDE = 0,
    STORAGE_INTERFACE_SATA = 1,
    STORAGE_INTERFACE_NVME = 2,
    STORAGE_INTERFACE_USB = 3,
    STORAGE_INTERFACE_SCSI = 4
} storage_interface_t;

// Storage device information
typedef struct {
    char model[64];             // Device model
    char serial[32];            // Serial number
    storage_type_t type;        // Storage type
    storage_interface_t interface; // Storage interface
    uint64_t size_mb;           // Size in MB
    uint8_t removable;          // Removable device
} storage_device_t;

// PCI device information
typedef struct {
    uint8_t bus;                // PCI bus number
    uint8_t device;             // PCI device number
    uint8_t function;           // PCI function number
    uint16_t vendor_id;         // Vendor ID
    uint16_t device_id;         // Device ID
    uint8_t class_code;         // Class code
    uint8_t subclass;           // Subclass
    uint8_t prog_if;            // Programming interface
    uint8_t revision;           // Revision
    uint32_t bar[6];            // Base address registers
} pci_device_t;

// USB device types
typedef enum {
    USB_TYPE_HUB = 0,
    USB_TYPE_KEYBOARD = 1,
    USB_TYPE_MOUSE = 2,
    USB_TYPE_STORAGE = 3,
    USB_TYPE_AUDIO = 4,
    USB_TYPE_VIDEO = 5,
    USB_TYPE_NETWORK = 6,
    USB_TYPE_HID = 7
} usb_type_t;

// USB speeds
typedef enum {
    USB_SPEED_LOW = 0,         // 1.5 Mbps
    USB_SPEED_FULL = 1,        // 12 Mbps
    USB_SPEED_HIGH = 2,         // 480 Mbps
    USB_SPEED_SUPER = 3,        // 5 Gbps
    USB_SPEED_SUPER_PLUS = 4    // 10 Gbps
} usb_speed_t;

// USB device information
typedef struct {
    char manufacturer[64];     // Manufacturer
    char product[64];           // Product name
    char serial[32];            // Serial number
    uint8_t vendor_id;          // Vendor ID
    uint8_t product_id;         // Product ID
    usb_type_t type;            // Device type
    usb_speed_t speed;          // Device speed
    uint8_t ports;              // Number of ports (for hubs)
} usb_device_t;

// Network device types
typedef enum {
    NETWORK_TYPE_ETHERNET = 0,
    NETWORK_TYPE_WIFI = 1,
    NETWORK_TYPE_BLUETOOTH = 2,
    NETWORK_TYPE_CELLULAR = 3
} network_type_t;

// Network device information
typedef struct {
    pci_device_t pci_device;    // PCI device information
    network_type_t type;        // Network type
    uint32_t speed_mbps;        // Speed in Mbps
    uint8_t mac_address[6];     // MAC address
    char driver[32];            // Driver name
    uint8_t connected;          // Connected status
} network_device_t;

// Audio device types
typedef enum {
    AUDIO_TYPE_HDA = 0,         // High Definition Audio
    AUDIO_TYPE_AC97 = 1,        // AC97 Audio
    AUDIO_TYPE_USB = 2,         // USB Audio
    AUDIO_TYPE_BLUETOOTH = 3    // Bluetooth Audio
} audio_type_t;

// Audio device information
typedef struct {
    pci_device_t pci_device;    // PCI device information
    audio_type_t type;           // Audio type
    uint8_t channels;            // Number of channels
    uint32_t sample_rate;        // Sample rate
    uint8_t bits_per_sample;     // Bits per sample
    char driver[32];            // Driver name
} audio_device_t;

// Hardware detection results
typedef struct {
    uint8_t initialized;        // Detection initialized
    cpu_info_t cpu_info;         // CPU information
    memory_info_t memory_info;   // Memory information
    storage_device_t storage_devices[16]; // Storage devices
    uint32_t storage_count;      // Number of storage devices
    pci_device_t pci_devices[64]; // PCI devices
    uint32_t pci_count;          // Number of PCI devices
    usb_device_t usb_devices[32]; // USB devices
    uint32_t usb_count;          // Number of USB devices
    network_device_t network_devices[16]; // Network devices
    uint32_t network_count;      // Number of network devices
    audio_device_t audio_devices[8]; // Audio devices
    uint32_t audio_count;        // Number of audio devices
} hardware_detection_t;

// Hardware detection functions
uint8_t hardware_detection_init(void);
hardware_detection_t* hardware_get_detection_results(void);
void hardware_print_info(void);

// CPU detection
uint8_t cpu_detect_info(cpu_info_t* cpu_info);

// Memory detection
uint8_t memory_detect_info(memory_info_t* mem_info);

// Storage detection
uint8_t storage_detect_devices(void);

// PCI detection
uint8_t pci_detect_devices(void);

// USB detection
uint8_t usb_detect_devices(void);

// Network detection
uint8_t network_detect_devices(void);

// Audio detection
uint8_t audio_detect_devices(void);

// Helper functions
void cpuid(uint32_t leaf, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx);
uint32_t cpu_measure_frequency(void);
uint16_t pci_read_config_word(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset);
uint8_t pci_read_config_byte(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset);
uint32_t pci_read_config_dword(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset);
uint8_t storage_detect_ata(uint8_t channel, storage_device_t* device);
uint8_t storage_detect_sata(uint8_t port, storage_device_t* device);
uint8_t usb_init_controllers(void);
uint8_t usb_enumerate_device(uint8_t controller, uint8_t port, usb_device_t* device);

#endif // HARDWARE_H
