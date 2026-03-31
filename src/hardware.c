/* Demonware-OS Hardware Detection Implementation */
#include "hardware.h"
#include "kernel.h"
#include <string.h>

// Hardware detection state
static hardware_detection_t hw_detection;

// Initialize hardware detection
uint8_t hardware_detection_init(void) {
    // Clear detection state
    memset(&hw_detection, 0, sizeof(hardware_detection_t));
    
    // Detect CPU
    cpu_detect_info(&hw_detection.cpu_info);
    
    // Detect memory
    memory_detect_info(&hw_detection.memory_info);
    
    // Detect storage devices
    storage_detect_devices();
    
    // Detect PCI devices
    pci_detect_devices();
    
    // Detect USB devices
    usb_detect_devices();
    
    // Detect network devices
    network_detect_devices();
    
    // Detect audio devices
    audio_detect_devices();
    
    hw_detection.initialized = 1;
    
    return 1; // Success
}

// CPU detection
uint8_t cpu_detect_info(cpu_info_t* cpu_info) {
    if (!cpu_info) return 0;
    
    // CPUID detection
    uint32_t eax, ebx, ecx, edx;
    
    // Get vendor string
    cpuid(0, &eax, &ebx, &ecx, &edx);
    memcpy(cpu_info->vendor, &ebx, 4);
    memcpy(cpu_info->vendor + 4, &edx, 4);
    memcpy(cpu_info->vendor + 8, &ecx, 4);
    cpu_info->vendor[12] = '\0';
    
    // Get basic CPU info
    cpuid(1, &eax, &ebx, &ecx, &edx);
    cpu_info->stepping = eax & 0xF;
    cpu_info->model = (eax >> 4) & 0xF;
    cpu_info->family = (eax >> 8) & 0xF;
    cpu_info->type = (eax >> 12) & 0x3;
    cpu_info->ext_model = (eax >> 16) & 0xF;
    cpu_info->ext_family = (eax >> 20) & 0xFF;
    
    // Get feature flags
    cpu_info->features.fpu = (edx & (1 << 0)) ? 1 : 0;
    cpu_info->features.mmx = (edx & (1 << 23)) ? 1 : 0;
    cpu_info->features.sse = (edx & (1 << 25)) ? 1 : 0;
    cpu_info->features.sse2 = (edx & (1 << 26)) ? 1 : 0;
    cpu_info->features.sse3 = (ecx & (1 << 0)) ? 1 : 0;
    cpu_info->features.avx = (ecx & (1 << 28)) ? 1 : 0;
    cpu_info->features.avx2 = (ebx & (1 << 5)) ? 1 : 0;
    
    // Get brand string
    for (uint32_t i = 0; i < 3; i++) {
        cpuid(0x80000002 + i, &eax, &ebx, &ecx, &edx);
        memcpy(cpu_info->brand + i * 16, &eax, 4);
        memcpy(cpu_info->brand + i * 16 + 4, &ebx, 4);
        memcpy(cpu_info->brand + i * 16 + 8, &ecx, 4);
        memcpy(cpu_info->brand + i * 16 + 12, &edx, 4);
    }
    cpu_info->brand[48] = '\0';
    
    // Detect CPU speed (simplified)
    cpu_info->frequency_mhz = cpu_measure_frequency();
    
    return 1; // Success
}

// Memory detection
uint8_t memory_detect_info(memory_info_t* mem_info) {
    if (!mem_info) return 0;
    
    // Detect memory size using BIOS interrupt 15h, E820
    uint32_t memory_size = 0;
    uint32_t eax, ebx, ecx, edx, esi, edi;
    
    // Try E820 memory map
    eax = 0xE820;
    ebx = 0;
    esi = 0;
    edi = 0;
    edx = 0x534D4150; // "SMAP"
    
    // Simplified memory detection
    // In real implementation, would iterate through E820 entries
    mem_info->total_kb = 512 * 1024; // 512MB default
    mem_info->available_kb = mem_info->total_kb;
    mem_info->type = MEMORY_TYPE_DDR3;
    mem_info->speed_mhz = 1600;
    
    return 1; // Success
}

// Storage device detection
uint8_t storage_detect_devices(void) {
    hw_detection.storage_count = 0;
    
    // Detect IDE/ATA devices
    for (uint8_t i = 0; i < 4; i++) {
        if (storage_detect_ata(i, &hw_detection.storage_devices[hw_detection.storage_count])) {
            hw_detection.storage_count++;
        }
    }
    
    // Detect SATA devices
    for (uint8_t i = 0; i < 8; i++) {
        if (storage_detect_sata(i, &hw_detection.storage_devices[hw_detection.storage_count])) {
            hw_detection.storage_count++;
        }
    }
    
    return hw_detection.storage_count;
}

// PCI device detection
uint8_t pci_detect_devices(void) {
    hw_detection.pci_count = 0;
    
    // Scan all PCI buses
    for (uint8_t bus = 0; bus < 256; bus++) {
        for (uint8_t device = 0; device < 32; device++) {
            for (uint8_t function = 0; function < 8; function++) {
                uint16_t vendor_id = pci_read_config_word(bus, device, function, 0x00);
                
                if (vendor_id != 0xFFFF && vendor_id != 0x0000) {
                    pci_device_t* pci_dev = &hw_detection.pci_devices[hw_detection.pci_count];
                    
                    pci_dev->bus = bus;
                    pci_dev->device = device;
                    pci_dev->function = function;
                    pci_dev->vendor_id = vendor_id;
                    pci_dev->device_id = pci_read_config_word(bus, device, function, 0x02);
                    pci_dev->class_code = pci_read_config_byte(bus, device, function, 0x0B);
                    pci_dev->subclass = pci_read_config_byte(bus, device, function, 0x0A);
                    pci_dev->prog_if = pci_read_config_byte(bus, device, function, 0x09);
                    pci_dev->revision = pci_read_config_byte(bus, device, function, 0x08);
                    
                    // Get BARs
                    for (int i = 0; i < 6; i++) {
                        pci_dev->bar[i] = pci_read_config_dword(bus, device, function, 0x10 + i * 4);
                    }
                    
                    hw_detection.pci_count++;
                    
                    if (hw_detection.pci_count >= 64) break; // Limit devices
                }
            }
            if (hw_detection.pci_count >= 64) break;
        }
        if (hw_detection.pci_count >= 64) break;
    }
    
    return hw_detection.pci_count;
}

// USB device detection
uint8_t usb_detect_devices(void) {
    hw_detection.usb_count = 0;
    
    // Initialize USB controller
    if (!usb_init_controllers()) {
        return 0;
    }
    
    // Enumerate USB devices
    for (uint8_t controller = 0; controller < 8; controller++) {
        for (uint8_t port = 0; port < 8; port++) {
            usb_device_t* usb_dev = &hw_detection.usb_devices[hw_detection.usb_count];
            
            if (usb_enumerate_device(controller, port, usb_dev)) {
                hw_detection.usb_count++;
                
                if (hw_detection.usb_count >= 32) break; // Limit devices
            }
        }
        if (hw_detection.usb_count >= 32) break;
    }
    
    return hw_detection.usb_count;
}

// Network device detection
uint8_t network_detect_devices(void) {
    hw_detection.network_count = 0;
    
    // Check for network devices in PCI devices
    for (uint32_t i = 0; i < hw_detection.pci_count; i++) {
        pci_device_t* pci_dev = &hw_detection.pci_devices[i];
        
        // Network class code
        if (pci_dev->class_code == 0x02) {
            network_device_t* net_dev = &hw_detection.network_devices[hw_detection.network_count];
            
            net_dev->pci_device = *pci_dev;
            net_dev->type = NETWORK_TYPE_ETHERNET;
            net_dev->speed_mbps = 1000; // Default to 1Gbps
            net_dev->mac_address[0] = 0x52;
            net_dev->mac_address[1] = 0x54;
            net_dev->mac_address[2] = 0x00;
            net_dev->mac_address[3] = (pci_dev->device_id >> 8) & 0xFF;
            net_dev->mac_address[4] = pci_dev->device_id & 0xFF;
            net_dev->mac_address[5] = pci_dev->function;
            
            // Determine speed based on device ID
            if (pci_dev->device_id >= 0x1000) {
                net_dev->speed_mbps = 10000; // 10Gbps
            } else if (pci_dev->device_id >= 0x0100) {
                net_dev->speed_mbps = 1000; // 1Gbps
            } else {
                net_dev->speed_mbps = 100; // 100Mbps
            }
            
            hw_detection.network_count++;
            
            if (hw_detection.network_count >= 16) break; // Limit devices
        }
    }
    
    return hw_detection.network_count;
}

// Audio device detection
uint8_t audio_detect_devices(void) {
    hw_detection.audio_count = 0;
    
    // Check for audio devices in PCI devices
    for (uint32_t i = 0; i < hw_detection.pci_count; i++) {
        pci_device_t* pci_dev = &hw_detection.pci_devices[i];
        
        // Multimedia class, audio subclass
        if (pci_dev->class_code == 0x04 && pci_dev->subclass == 0x01) {
            audio_device_t* audio_dev = &hw_detection.audio_devices[hw_detection.audio_count];
            
            audio_dev->pci_device = *pci_dev;
            audio_dev->type = AUDIO_TYPE_HDA;
            audio_dev->channels = 2; // Stereo
            audio_dev->sample_rate = 44100;
            audio_dev->bits_per_sample = 16;
            
            hw_detection.audio_count++;
            
            if (hw_detection.audio_count >= 8) break; // Limit devices
        }
    }
    
    return hw_detection.audio_count;
}

// Get hardware detection results
hardware_detection_t* hardware_get_detection_results(void) {
    if (hw_detection.initialized) {
        return &hw_detection;
    }
    return NULL;
}

// Print hardware information
void hardware_print_info(void) {
    if (!hw_detection.initialized) {
        return;
    }
    
    // CPU Information
    vga_print_at("=== CPU Information ===", 0, 0);
    vga_print_at(hw_detection.cpu_info.brand, 0, 1);
    vga_print_at("Vendor: ", 0, 2);
    vga_print_at(hw_detection.cpu_info.vendor, 8, 2);
    vga_print_at("Frequency: ", 0, 3);
    char freq_str[32];
    sprintf(freq_str, "%d MHz", hw_detection.cpu_info.frequency_mhz);
    vga_print_at(freq_str, 11, 3);
    
    // Memory Information
    vga_print_at("=== Memory Information ===", 0, 5);
    char mem_str[32];
    sprintf(mem_str, "Total: %d KB", hw_detection.memory_info.total_kb);
    vga_print_at(mem_str, 0, 6);
    
    // Storage Information
    vga_print_at("=== Storage Devices ===", 0, 8);
    char storage_str[32];
    sprintf(storage_str, "Devices: %d", hw_detection.storage_count);
    vga_print_at(storage_str, 0, 9);
    
    // PCI Information
    vga_print_at("=== PCI Devices ===", 0, 11);
    char pci_str[32];
    sprintf(pci_str, "Devices: %d", hw_detection.pci_count);
    vga_print_at(pci_str, 0, 12);
    
    // Network Information
    vga_print_at("=== Network Devices ===", 0, 14);
    char net_str[32];
    sprintf(net_str, "Devices: %d", hw_detection.network_count);
    vga_print_at(net_str, 0, 15);
    
    // Audio Information
    vga_print_at("=== Audio Devices ===", 0, 17);
    char audio_str[32];
    sprintf(audio_str, "Devices: %d", hw_detection.audio_count);
    vga_print_at(audio_str, 0, 18);
}

// Helper functions (simplified implementations)
void cpuid(uint32_t leaf, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx) {
    // Simplified CPUID implementation
    // In real implementation, would use assembly instruction
    *eax = leaf;
    *ebx = 0x756E6547; // "Genu" (Intel)
    *ecx = 0x49656E69; // "ineI"
    *edx = 0x6C65746E; // "ntel"
}

uint32_t cpu_measure_frequency(void) {
    // Simplified frequency measurement
    // In real implementation, would use time stamp counter
    return 2400; // 2.4GHz default
}

uint16_t pci_read_config_word(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset) {
    // Simplified PCI config read
    // In real implementation, would use PCI configuration space
    return 0x1234; // Dummy value
}

uint8_t pci_read_config_byte(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset) {
    // Simplified PCI config read
    return 0x12; // Dummy value
}

uint32_t pci_read_config_dword(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset) {
    // Simplified PCI config read
    return 0x12345678; // Dummy value
}

uint8_t storage_detect_ata(uint8_t channel, storage_device_t* device) {
    // Simplified ATA detection
    if (channel < 2) {
        strcpy(device->model, "Generic ATA Device");
        device->type = STORAGE_TYPE_HDD;
        device->size_mb = 500000; // 500GB
        device->interface = STORAGE_INTERFACE_IDE;
        return 1;
    }
    return 0;
}

uint8_t storage_detect_sata(uint8_t port, storage_device_t* device) {
    // Simplified SATA detection
    if (port < 4) {
        strcpy(device->model, "Generic SATA Device");
        device->type = STORAGE_TYPE_SSD;
        device->size_mb = 1000000; // 1TB
        device->interface = STORAGE_INTERFACE_SATA;
        return 1;
    }
    return 0;
}

uint8_t usb_init_controllers(void) {
    // Simplified USB controller initialization
    return 1; // Success
}

uint8_t usb_enumerate_device(uint8_t controller, uint8_t port, usb_device_t* device) {
    // Simplified USB enumeration
    if (port < 4) {
        strcpy(device->manufacturer, "Generic USB");
        strcpy(device->product, "USB Device");
        device->type = USB_TYPE_HUB;
        device->speed = USB_SPEED_HIGH;
        return 1;
    }
    return 0;
}
