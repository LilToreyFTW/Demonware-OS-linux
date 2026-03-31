/* Demonware-OS USB Device Support Implementation */
#include "usb.h"
#include "kernel.h"
#include "graphics.h"
#include <string.h>

// Global USB state
static usb_state_t usb_state;

// Initialize USB subsystem
char usb_init(void) {
    // Clear USB state
    memset(&usb_state, 0, sizeof(usb_state_t));
    
    // Initialize next device address
    usb_state.next_device_address = 1;
    
    // Register built-in HCDs
    usb_register_builtin_hcds();
    
    // Register built-in drivers
    usb_register_builtin_drivers();
    
    // Enumerate host controllers
    usb_enumerate_hcds();
    
    usb_state.initialized = 1;
    return 0;
}

// Shutdown USB subsystem
char usb_shutdown(void) {
    // Remove all devices
    for (uint32_t i = 0; i < usb_state.device_count; i++) {
        usb_remove_device(usb_state.devices[i].device_address);
    }
    
    // Shutdown all HCDs
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (usb_state.hcds[i].shutdown) {
            usb_state.hcds[i].shutdown(&usb_state.hcds[i]);
        }
    }
    
    usb_state.initialized = 0;
    usb_state.running = 0;
    return 0;
}

// Start USB subsystem
char usb_start(void) {
    if (!usb_state.initialized) {
        return -1;
    }
    
    // Initialize all HCDs
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (usb_state.hcds[i].init) {
            usb_state.hcds[i].init(&usb_state.hcds[i]);
        }
    }
    
    usb_state.running = 1;
    return 0;
}

// Stop USB subsystem
char usb_stop(void) {
    // Remove all devices
    for (uint32_t i = 0; i < usb_state.device_count; i++) {
        usb_remove_device(usb_state.devices[i].device_address);
    }
    
    usb_state.running = 0;
    return 0;
}

// Update USB subsystem
char usb_update(void) {
    if (!usb_state.running) {
        return -1;
    }
    
    // Update all HCDs
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        // Check for device connections/disconnections
        // In real implementation, would poll HCD for changes
    }
    
    return 0;
}

// ============================================================================
// HOST CONTROLLER MANAGEMENT
// ============================================================================

char usb_register_hcd(const usb_hcd_t* hcd) {
    if (!hcd || usb_state.hcd_count >= 8) {
        return -1;
    }
    
    memcpy(&usb_state.hcds[usb_state.hcd_count], hcd, sizeof(usb_hcd_t));
    usb_state.hcd_count++;
    
    return 0;
}

char usb_unregister_hcd(const char* name) {
    if (!name) {
        return -1;
    }
    
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (strcmp(usb_state.hcds[i].name, name) == 0) {
            // Shift remaining HCDs
            for (uint32_t j = i; j < usb_state.hcd_count - 1; j++) {
                usb_state.hcds[j] = usb_state.hcds[j + 1];
            }
            usb_state.hcd_count--;
            return 0;
        }
    }
    
    return -1; // HCD not found
}

char usb_enumerate_hcds(void) {
    // Simulate HCD enumeration
    // In real implementation, would scan PCI for USB controllers
    
    // Add UHCI HCD
    usb_hcd_t* uhci = &usb_state.hcds[usb_state.hcd_count++];
    strcpy(uhci->name, "UHCI");
    strcpy(uhci->version, "1.0");
    uhci->type = 1; // UHCI
    uhci->num_ports = 2;
    uhci->base_address = 0x0000; // Simulated base address
    uhci->probe = uhci_probe;
    uhci->init = uhci_init;
    uhci->shutdown = uhci_shutdown;
    uhci->reset_port = uhci_reset_port;
    uhci->enable_port = uhci_enable_port;
    uhci->disable_port = uhci_disable_port;
    uhci->control_transfer = uhci_control_transfer;
    uhci->bulk_transfer = uhci_bulk_transfer;
    uhci->interrupt_transfer = uhci_interrupt_transfer;
    uhci->isochronous_transfer = uhci_isochronous_transfer;
    
    // Add EHCI HCD
    if (usb_state.hcd_count < 8) {
        usb_hcd_t* ehci = &usb_state.hcds[usb_state.hcd_count++];
        strcpy(ehci->name, "EHCI");
        strcpy(ehci->version, "2.0");
        ehci->type = 2; // EHCI
        ehci->num_ports = 4;
        ehci->base_address = 0x1000; // Simulated base address
        ehci->probe = ehci_probe;
        ehci->init = ehci_init;
        ehci->shutdown = ehci_shutdown;
        ehci->reset_port = ehci_reset_port;
        ehci->enable_port = ehci_enable_port;
        ehci->disable_port = ehci_disable_port;
        ehci->control_transfer = ehci_control_transfer;
        ehci->bulk_transfer = ehci_bulk_transfer;
        ehci->interrupt_transfer = ehci_interrupt_transfer;
        ehci->isochronous_transfer = ehci_isochronous_transfer;
    }
    
    return 0;
}

usb_hcd_t* usb_get_hcd(const char* name) {
    if (!name) {
        return NULL;
    }
    
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (strcmp(usb_state.hcds[i].name, name) == 0) {
            return &usb_state.hcds[i];
        }
    }
    
    return NULL;
}

// ============================================================================
// DEVICE MANAGEMENT
// ============================================================================

char usb_add_device(uint8_t port, usb_speed_t speed) {
    if (usb_state.device_count >= USB_MAX_DEVICES) {
        return -1; // Too many devices
    }
    
    usb_device_t* device = &usb_state.devices[usb_state.device_count];
    
    // Initialize device
    memset(device, 0, sizeof(usb_device_t));
    device->device_address = usb_state.next_device_address++;
    device->speed = speed;
    device->state = USB_STATE_ATTACHED;
    device->port_number = port;
    device->level = 1; // Root hub level
    
    // Get device descriptor
    usb_get_device_descriptor(device->device_address, &device->descriptor);
    
    // Extract vendor and product IDs
    device->vendor_id = device->descriptor.vendor_id;
    device->product_id = device->descriptor.product_id;
    
    // Get string descriptors
    if (device->descriptor.manufacturer_string) {
        usb_get_string_descriptor(device->device_address, device->descriptor.manufacturer_string,
                                device->manufacturer, sizeof(device->manufacturer));
    }
    
    if (device->descriptor.product_string) {
        usb_get_string_descriptor(device->device_address, device->descriptor.product_string,
                                device->product, sizeof(device->product));
    }
    
    if (device->descriptor.serial_number_string) {
        usb_get_string_descriptor(device->device_address, device->descriptor.serial_number_string,
                                device->serial_number, sizeof(device->serial_number));
    }
    
    // Get configuration descriptors
    for (uint8_t i = 0; i < device->descriptor.num_configurations && i < USB_MAX_CONFIGURATIONS; i++) {
        usb_get_configuration_descriptor(device->device_address, i, 
                                        &device->configurations[i]);
    }
    
    device->num_configurations = device->descriptor.num_configurations;
    
    // Set device address
    usb_set_device_address(0, device->device_address); // Use address 0 for setup
    
    // Probe drivers
    usb_probe_drivers(device);
    
    // Set default configuration
    if (device->num_configurations > 0) {
        usb_set_device_configuration(device->device_address, 1);
        device->active_configuration = 1;
        device->state = USB_STATE_CONFIGURED;
    }
    
    usb_state.device_count++;
    return 0;
}

char usb_remove_device(uint8_t device_address) {
    for (uint32_t i = 0; i < usb_state.device_count; i++) {
        if (usb_state.devices[i].device_address == device_address) {
            usb_device_t* device = &usb_state.devices[i];
            
            // Call driver shutdown
            if (device->driver_data) {
                // In real implementation, would call driver shutdown
            }
            
            // Remove device from list
            for (uint32_t j = i; j < usb_state.device_count - 1; j++) {
                usb_state.devices[j] = usb_state.devices[j + 1];
            }
            usb_state.device_count--;
            
            return 0;
        }
    }
    
    return -1; // Device not found
}

char usb_get_device_list(usb_device_t** devices, uint32_t* count) {
    if (!devices || !count) {
        return -1;
    }
    
    *devices = usb_state.devices;
    *count = usb_state.device_count;
    
    return 0;
}

usb_device_t* usb_get_device(uint8_t device_address) {
    for (uint32_t i = 0; i < usb_state.device_count; i++) {
        if (usb_state.devices[i].device_address == device_address) {
            return &usb_state.devices[i];
        }
    }
    
    return NULL;
}

char usb_set_device_address(uint8_t device_address, uint8_t new_address) {
    usb_setup_packet_t setup;
    
    setup.request_type = 0x00; // Standard request, device, OUT
    setup.request = USB_REQ_SET_ADDRESS;
    setup.value = new_address;
    setup.index = 0;
    setup.length = 0;
    
    return usb_control_transfer(device_address, &setup, NULL, 0);
}

char usb_set_device_configuration(uint8_t device_address, uint8_t configuration) {
    usb_setup_packet_t setup;
    
    setup.request_type = 0x00; // Standard request, device, OUT
    setup.request = USB_REQ_SET_CONFIGURATION;
    setup.value = configuration;
    setup.index = 0;
    setup.length = 0;
    
    return usb_control_transfer(device_address, &setup, NULL, 0);
}

// ============================================================================
// TRANSFER FUNCTIONS
// ============================================================================

int usb_control_transfer(uint8_t device_address, usb_setup_packet_t* setup, void* data, uint16_t size) {
    usb_device_t* device = usb_get_device(device_address);
    if (!device || !setup) {
        return -1;
    }
    
    // Find appropriate HCD
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (usb_state.hcds[i].control_transfer) {
            return usb_state.hcds[i].control_transfer(&usb_state.hcds[i], device_address, setup, data, size);
        }
    }
    
    return -1; // No HCD available
}

int usb_bulk_transfer(uint8_t device_address, uint8_t endpoint_addr, void* data, uint16_t size) {
    usb_device_t* device = usb_get_device(device_address);
    if (!device) {
        return -1;
    }
    
    // Find appropriate HCD
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (usb_state.hcds[i].bulk_transfer) {
            return usb_state.hcds[i].bulk_transfer(&usb_state.hcds[i], device_address, endpoint_addr, data, size);
        }
    }
    
    return -1; // No HCD available
}

int usb_interrupt_transfer(uint8_t device_address, uint8_t endpoint_addr, void* data, uint16_t size) {
    usb_device_t* device = usb_get_device(device_address);
    if (!device) {
        return -1;
    }
    
    // Find appropriate HCD
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (usb_state.hcds[i].interrupt_transfer) {
            return usb_state.hcds[i].interrupt_transfer(&usb_state.hcds[i], device_address, endpoint_addr, data, size);
        }
    }
    
    return -1; // No HCD available
}

int usb_isochronous_transfer(uint8_t device_address, uint8_t endpoint_addr, void* data, uint16_t size) {
    usb_device_t* device = usb_get_device(device_address);
    if (!device) {
        return -1;
    }
    
    // Find appropriate HCD
    for (uint32_t i = 0; i < usb_state.hcd_count; i++) {
        if (usb_state.hcds[i].isochronous_transfer) {
            return usb_state.hcds[i].isochronous_transfer(&usb_state.hcds[i], device_address, endpoint_addr, data, size);
        }
    }
    
    return -1; // No HCD available
}

// ============================================================================
// DRIVER MANAGEMENT
// ============================================================================

char usb_register_driver(const usb_driver_t* driver) {
    if (!driver || usb_state.driver_count >= 32) {
        return -1;
    }
    
    memcpy(&usb_state.drivers[usb_state.driver_count], driver, sizeof(usb_driver_t));
    usb_state.driver_count++;
    
    return 0;
}

char usb_unregister_driver(const char* name) {
    if (!name) {
        return -1;
    }
    
    for (uint32_t i = 0; i < usb_state.driver_count; i++) {
        if (strcmp(usb_state.drivers[i].name, name) == 0) {
            // Shift remaining drivers
            for (uint32_t j = i; j < usb_state.driver_count - 1; j++) {
                usb_state.drivers[j] = usb_state.drivers[j + 1];
            }
            usb_state.driver_count--;
            return 0;
        }
    }
    
    return -1; // Driver not found
}

char usb_probe_drivers(usb_device_t* device) {
    if (!device) {
        return -1;
    }
    
    for (uint32_t i = 0; i < usb_state.driver_count; i++) {
        usb_driver_t* driver = &usb_state.drivers[i];
        
        // Check class match
        if (driver->device_class == device->descriptor.device_class ||
            driver->device_class == USB_CLASS_PER_INTERFACE) {
            
            // Check vendor/product match
            if ((driver->vendor_id == 0xFFFF || driver->vendor_id == device->vendor_id) &&
                (driver->product_id == 0xFFFF || driver->product_id == device->product_id)) {
                
                // Probe driver
                if (driver->probe && driver->probe(device) == 0) {
                    // Initialize driver
                    if (driver->init) {
                        driver->init(device);
                    }
                    return 0;
                }
            }
        }
    }
    
    return -1; // No driver found
}

usb_driver_t* usb_find_driver(usb_device_t* device) {
    if (!device) {
        return NULL;
    }
    
    for (uint32_t i = 0; i < usb_state.driver_count; i++) {
        usb_driver_t* driver = &usb_state.drivers[i];
        
        if (driver->device_class == device->descriptor.device_class ||
            driver->device_class == USB_CLASS_PER_INTERFACE) {
            
            if ((driver->vendor_id == 0xFFFF || driver->vendor_id == device->vendor_id) &&
                (driver->product_id == 0xFFFF || driver->product_id == device->product_id)) {
                return driver;
            }
        }
    }
    
    return NULL;
}

// ============================================================================
// DESCRIPTOR FUNCTIONS
// ============================================================================

char usb_get_device_descriptor(uint8_t device_address, usb_device_descriptor_t* descriptor) {
    usb_setup_packet_t setup;
    
    setup.request_type = 0x80; // Standard request, device, IN
    setup.request = USB_REQ_GET_DESCRIPTOR;
    setup.value = (USB_DESC_DEVICE << 8) | 0; // Device descriptor, index 0
    setup.index = 0;
    setup.length = sizeof(usb_device_descriptor_t);
    
    int result = usb_control_transfer(device_address, &setup, descriptor, sizeof(usb_device_descriptor_t));
    return (result == sizeof(usb_device_descriptor_t)) ? 0 : -1;
}

char usb_get_configuration_descriptor(uint8_t device_address, uint8_t config_index, 
                                      usb_configuration_descriptor_t* descriptor) {
    usb_setup_packet_t setup;
    
    setup.request_type = 0x80; // Standard request, device, IN
    setup.request = USB_REQ_GET_DESCRIPTOR;
    setup.value = (USB_DESC_CONFIGURATION << 8) | config_index;
    setup.index = 0;
    setup.length = sizeof(usb_configuration_descriptor_t);
    
    int result = usb_control_transfer(device_address, &setup, descriptor, sizeof(usb_configuration_descriptor_t));
    return (result == sizeof(usb_configuration_descriptor_t)) ? 0 : -1;
}

char usb_get_string_descriptor(uint8_t device_address, uint8_t string_index, char* buffer, uint16_t size) {
    usb_setup_packet_t setup;
    uint8_t temp_buffer[256];
    
    setup.request_type = 0x80; // Standard request, device, IN
    setup.request = USB_REQ_GET_DESCRIPTOR;
    setup.value = (USB_DESC_STRING << 8) | string_index;
    setup.index = 0x0409; // English language
    setup.length = sizeof(temp_buffer);
    
    int result = usb_control_transfer(device_address, &setup, temp_buffer, sizeof(temp_buffer));
    if (result < 0) {
        return -1;
    }
    
    // Parse string descriptor (skip first 2 bytes)
    uint16_t length = temp_buffer[0];
    if (length > 2) {
        uint16_t chars = (length - 2) / 2;
        for (uint16_t i = 0; i < chars && i < size - 1; i++) {
            buffer[i] = temp_buffer[2 + i * 2]; // Get low byte
        }
        buffer[chars] = '\0';
    } else {
        buffer[0] = '\0';
    }
    
    return 0;
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

const char* usb_get_class_name(usb_class_t class) {
    switch (class) {
        case USB_CLASS_AUDIO: return "Audio";
        case USB_CLASS_COMMUNICATIONS: return "Communications";
        case USB_CLASS_HID: return "HID";
        case USB_CLASS_PHYSICAL: return "Physical";
        case USB_CLASS_IMAGE: return "Image";
        case USB_CLASS_PRINTER: return "Printer";
        case USB_CLASS_MASS_STORAGE: return "Mass Storage";
        case USB_CLASS_HUB: return "Hub";
        case USB_CLASS_CDC_DATA: return "CDC Data";
        case USB_CLASS_SMART_CARD: return "Smart Card";
        case USB_CLASS_CONTENT_SECURITY: return "Content Security";
        case USB_CLASS_VIDEO: return "Video";
        case USB_CLASS_PERSONAL_HEALTHCARE: return "Personal Healthcare";
        case USB_CLASS_AUDIO_VIDEO: return "Audio/Video";
        case USB_CLASS_BILLBOARD: return "Billboard";
        case USB_CLASS_TYPE_C_BRIDGE: return "Type-C Bridge";
        case USB_CLASS_DIAGNOSTIC: return "Diagnostic";
        case USB_CLASS_WIRELESS: return "Wireless";
        case USB_CLASS_MISCELLANEOUS: return "Miscellaneous";
        case USB_CLASS_VENDOR_SPECIFIC: return "Vendor Specific";
        default: return "Unknown";
    }
}

const char* usb_get_speed_name(usb_speed_t speed) {
    switch (speed) {
        case USB_SPEED_LOW: return "Low (1.5 Mbps)";
        case USB_SPEED_FULL: return "Full (12 Mbps)";
        case USB_SPEED_HIGH: return "High (480 Mbps)";
        case USB_SPEED_SUPER: return "Super (5 Gbps)";
        case USB_SPEED_UNKNOWN: return "Unknown";
        default: return "Invalid";
    }
}

// ============================================================================
// HCD IMPLEMENTATIONS
// ============================================================================

// UHCI HCD
static char uhci_probe(uint16_t vendor, uint16_t device) {
    return (vendor == 0x8086 && (device == 0x7020 || device == 0x7021 || device == 0x7022)) ? 1 : 0;
}

static char uhci_init(usb_hcd_t* hcd) {
    // Simulate UHCI initialization
    return 0;
}

static char uhci_shutdown(usb_hcd_t* hcd) {
    // Simulate UHCI shutdown
    return 0;
}

static char uhci_reset_port(usb_hcd_t* hcd, uint8_t port) {
    // Simulate port reset
    return 0;
}

static char uhci_enable_port(usb_hcd_t* hcd, uint8_t port) {
    // Simulate port enable
    return 0;
}

static char uhci_disable_port(usb_hcd_t* hcd, uint8_t port) {
    // Simulate port disable
    return 0;
}

static int uhci_control_transfer(usb_hcd_t* hcd, uint8_t device_addr, 
                                usb_setup_packet_t* setup, void* data, uint16_t size) {
    // Simulate control transfer
    return size;
}

static int uhci_bulk_transfer(usb_hcd_t* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                              void* data, uint16_t size) {
    // Simulate bulk transfer
    return size;
}

static int uhci_interrupt_transfer(usb_hcd_t* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                                   void* data, uint16_t size) {
    // Simulate interrupt transfer
    return size;
}

static int uhci_isochronous_transfer(usb_hcd_t* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                                      void* data, uint16_t size) {
    // Simulate isochronous transfer
    return size;
}

// EHCI HCD
static char ehci_probe(uint16_t vendor, uint16_t device) {
    return (vendor == 0x8086 && (device == 0x3A3A || device == 0x3A3B || device == 0x3A3C)) ? 1 : 0;
}

static char ehci_init(usb_hcd_t* hcd) {
    // Simulate EHCI initialization
    return 0;
}

static char ehci_shutdown(usb_hcd_t* hcd) {
    // Simulate EHCI shutdown
    return 0;
}

static char ehci_reset_port(usb_hcd_t* hcd, uint8_t port) {
    // Simulate port reset
    return 0;
}

static char ehci_enable_port(usb_hcd_t* hcd, uint8_t port) {
    // Simulate port enable
    return 0;
}

static char ehci_disable_port(usb_hcd_t* hcd, uint8_t port) {
    // Simulate port disable
    return 0;
}

static int ehci_control_transfer(usb_hcd_t* hcd, uint8_t device_addr, 
                                usb_setup_packet_t* setup, void* data, uint16_t size) {
    // Simulate control transfer
    return size;
}

static int ehci_bulk_transfer(usb_hcd_t* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                              void* data, uint16_t size) {
    // Simulate bulk transfer
    return size;
}

static int ehci_interrupt_transfer(usb_hcd_t* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                                   void* data, uint16_t size) {
    // Simulate interrupt transfer
    return size;
}

static int ehci_isochronous_transfer(usb_hcd_t* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                                      void* data, uint16_t size) {
    // Simulate isochronous transfer
    return size;
}

// ============================================================================
// BUILT-IN REGISTRATION
// ============================================================================

char usb_register_builtin_hcds(void) {
    // HCDs are already declared as extern
    return 0;
}

char usb_register_builtin_drivers(void) {
    // Register HID driver
    usb_driver_t hid_driver = {
        .name = "HID",
        .device_class = USB_CLASS_HID,
        .device_subclass = 0,
        .device_protocol = 0,
        .vendor_id = 0xFFFF,
        .product_id = 0xFFFF
    };
    usb_register_driver(&hid_driver);
    
    // Register Mass Storage driver
    usb_driver_t mass_storage_driver = {
        .name = "Mass Storage",
        .device_class = USB_CLASS_MASS_STORAGE,
        .device_subclass = 0,
        .device_protocol = 0,
        .vendor_id = 0xFFFF,
        .product_id = 0xFFFF
    };
    usb_register_driver(&mass_storage_driver);
    
    // Register Hub driver
    usb_driver_t hub_driver = {
        .name = "Hub",
        .device_class = USB_CLASS_HUB,
        .device_subclass = 0,
        .device_protocol = 0,
        .vendor_id = 0xFFFF,
        .product_id = 0xFFFF
    };
    usb_register_driver(&hub_driver);
    
    return 0;
}

// ============================================================================
// STATISTICS
// ============================================================================

char usb_get_stats(usb_stats_t* stats) {
    if (!stats) {
        return -1;
    }
    
    memset(stats, 0, sizeof(usb_stats_t));
    stats->devices_connected = usb_state.device_count;
    
    return 0;
}
