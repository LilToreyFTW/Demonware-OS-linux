/* Demonware-OS USB Device Support */
#ifndef USB_H
#define USB_H

#include "types.h"

// USB constants
#define USB_MAX_DEVICES 128           // Maximum USB devices
#define USB_MAX_ENDPOINTS 32          // Maximum endpoints per device
#define USB_MAX_INTERFACES 8           // Maximum interfaces per device
#define USB_MAX_CONFIGURATIONS 8       // Maximum configurations per device
#define USB_MAX_HCD_PORTS 16           // Maximum ports per HCD
#define USB_MAX_TRANSFER_SIZE 65536   // Maximum transfer size
#define USB_CONTROL_TIMEOUT 5000       // Control transfer timeout (ms)

// USB speeds
typedef enum {
    USB_SPEED_LOW = 0,               // Low speed (1.5 Mbps)
    USB_SPEED_FULL = 1,              // Full speed (12 Mbps)
    USB_SPEED_HIGH = 2,              // High speed (480 Mbps)
    USB_SPEED_SUPER = 3,             // Super speed (5 Gbps)
    USB_SPEED_UNKNOWN = 4            // Unknown speed
} usb_speed_t;

// USB device classes
typedef enum {
    USB_CLASS_PER_INTERFACE = 0x00,  // Class defined at interface level
    USB_CLASS_AUDIO = 0x01,          // Audio device
    USB_CLASS_COMMUNICATIONS = 0x02,  // Communications device
    USB_CLASS_HID = 0x03,            // Human Interface Device
    USB_CLASS_PHYSICAL = 0x05,       // Physical device
    USB_CLASS_IMAGE = 0x06,          // Imaging device
    USB_CLASS_PRINTER = 0x07,        // Printer
    USB_CLASS_MASS_STORAGE = 0x08,   // Mass storage
    USB_CLASS_HUB = 0x09,            // Hub
    USB_CLASS_CDC_DATA = 0x0A,       // CDC-Data
    USB_CLASS_SMART_CARD = 0x0B,      // Smart card
    USB_CLASS_CONTENT_SECURITY = 0x0D, // Content security
    USB_CLASS_VIDEO = 0x0E,          // Video device
    USB_CLASS_PERSONAL_HEALTHCARE = 0x0F, // Personal healthcare
    USB_CLASS_AUDIO_VIDEO = 0x10,    // Audio/Video device
    USB_CLASS_BILLBOARD = 0x11,       // Billboard device
    USB_CLASS_TYPE_C_BRIDGE = 0x12,  // USB Type-C Bridge
    USB_CLASS_DIAGNOSTIC = 0xDC,     // Diagnostic device
    USB_CLASS_WIRELESS = 0xE0,       // Wireless controller
    USB_CLASS_MISCELLANEOUS = 0xEF,   // Miscellaneous device
    USB_CLASS_VENDOR_SPECIFIC = 0xFF  // Vendor specific
} usb_class_t;

// USB transfer types
typedef enum {
    USB_TRANSFER_CONTROL = 0,        // Control transfer
    USB_TRANSFER_ISOCHRONOUS = 1,    // Isochronous transfer
    USB_TRANSFER_BULK = 2,           // Bulk transfer
    USB_TRANSFER_INTERRUPT = 3        // Interrupt transfer
} usb_transfer_type_t;

// USB endpoint types
typedef enum {
    USB_ENDPOINT_CONTROL = 0,        // Control endpoint
    USB_ENDPOINT_ISOCHRONOUS = 1,    // Isochronous endpoint
    USB_ENDPOINT_BULK = 2,           // Bulk endpoint
    USB_ENDPOINT_INTERRUPT = 3       // Interrupt endpoint
} usb_endpoint_type_t;

// USB device states
typedef enum {
    USB_STATE_ATTACHED = 0,          // Device attached
    USB_STATE_POWERED = 1,           // Device powered
    USB_STATE_DEFAULT = 2,           // Device in default state
    USB_STATE_ADDRESS = 3,           // Device addressed
    USB_STATE_CONFIGURED = 4,        // Device configured
    USB_STATE_SUSPENDED = 5          // Device suspended
} usb_device_state_t;

// USB request types
typedef enum {
    USB_REQUEST_STANDARD = 0,        // Standard request
    USB_REQUEST_CLASS = 1,           // Class-specific request
    USB_REQUEST_VENDOR = 2,          // Vendor-specific request
    USB_REQUEST_RESERVED = 3         // Reserved
} usb_request_type_t;

// USB standard requests
typedef enum {
    USB_REQ_GET_STATUS = 0,          // Get status
    USB_REQ_CLEAR_FEATURE = 1,       // Clear feature
    USB_REQ_SET_FEATURE = 3,         // Set feature
    USB_REQ_SET_ADDRESS = 5,         // Set address
    USB_REQ_GET_DESCRIPTOR = 6,      // Get descriptor
    USB_REQ_SET_DESCRIPTOR = 7,       // Set descriptor
    USB_REQ_GET_CONFIGURATION = 8,   // Get configuration
    USB_REQ_SET_CONFIGURATION = 9,   // Set configuration
    USB_REQ_GET_INTERFACE = 10,      // Get interface
    USB_REQ_SET_INTERFACE = 11,      // Set interface
    USB_REQ_SYNCH_FRAME = 12         // Synch frame
} usb_standard_request_t;

// USB descriptor types
typedef enum {
    USB_DESC_DEVICE = 0x01,          // Device descriptor
    USB_DESC_CONFIGURATION = 0x02,   // Configuration descriptor
    USB_DESC_STRING = 0x03,          // String descriptor
    USB_DESC_INTERFACE = 0x04,       // Interface descriptor
    USB_DESC_ENDPOINT = 0x05,        // Endpoint descriptor
    USB_DESC_DEVICE_QUALIFIER = 0x06, // Device qualifier
    USB_DESC_OTHER_SPEED = 0x07,     // Other speed configuration
    USB_DESC_INTERFACE_POWER = 0x08  // Interface power
} usb_descriptor_type_t;

// USB endpoint descriptor
typedef struct {
    uint8_t length;                  // Descriptor length
    uint8_t type;                    // Descriptor type
    uint8_t endpoint_address;        // Endpoint address
    uint8_t attributes;              // Attributes
    uint16_t max_packet_size;        // Maximum packet size
    uint8_t interval;                // Interval
} __attribute__((packed)) usb_endpoint_descriptor_t;

// USB interface descriptor
typedef struct {
    uint8_t length;                  // Descriptor length
    uint8_t type;                    // Descriptor type
    uint8_t interface_number;        // Interface number
    uint8_t alternate_setting;       // Alternate setting
    uint8_t num_endpoints;           // Number of endpoints
    uint8_t interface_class;         // Interface class
    uint8_t interface_subclass;      // Interface subclass
    uint8_t interface_protocol;      // Interface protocol
    uint8_t interface_string;        // Interface string
} __attribute__((packed)) usb_interface_descriptor_t;

// USB configuration descriptor
typedef struct {
    uint8_t length;                  // Descriptor length
    uint8_t type;                    // Descriptor type
    uint16_t total_length;           // Total length
    uint8_t num_interfaces;          // Number of interfaces
    uint8_t configuration_value;     // Configuration value
    uint8_t configuration_string;     // Configuration string
    uint8_t attributes;              // Attributes
    uint8_t max_power;               // Maximum power
} __attribute__((packed)) usb_configuration_descriptor_t;

// USB device descriptor
typedef struct {
    uint8_t length;                  // Descriptor length
    uint8_t type;                    // Descriptor type
    uint16_t usb_version;            // USB version
    uint8_t device_class;            // Device class
    uint8_t device_subclass;         // Device subclass
    uint8_t device_protocol;         // Device protocol
    uint8_t max_packet_size0;        // Max packet size for endpoint 0
    uint16_t vendor_id;              // Vendor ID
    uint16_t product_id;             // Product ID
    uint16_t device_version;         // Device version
    uint8_t manufacturer_string;     // Manufacturer string
    uint8_t product_string;          // Product string
    uint8_t serial_number_string;     // Serial number string
    uint8_t num_configurations;       // Number of configurations
} __attribute__((packed)) usb_device_descriptor_t;

// USB setup packet
typedef struct {
    uint8_t request_type;            // Request type
    uint8_t request;                 // Request
    uint16_t value;                  // Value
    uint16_t index;                  // Index
    uint16_t length;                 // Length
} __attribute__((packed)) usb_setup_packet_t;

// USB endpoint structure
typedef struct {
    uint8_t address;                 // Endpoint address
    usb_endpoint_type_t type;        // Endpoint type
    usb_transfer_type_t transfer_type; // Transfer type
    uint16_t max_packet_size;        // Maximum packet size
    uint8_t interval;                // Polling interval
    uint8_t direction;               // Direction (IN/OUT)
    void* driver_data;               // Driver-specific data
} usb_endpoint_t;

// USB interface structure
typedef struct {
    uint8_t interface_number;        // Interface number
    uint8_t alternate_setting;       // Alternate setting
    usb_class_t interface_class;     // Interface class
    uint8_t interface_subclass;      // Interface subclass
    uint8_t interface_protocol;      // Interface protocol
    uint8_t num_endpoints;           // Number of endpoints
    usb_endpoint_t endpoints[USB_MAX_ENDPOINTS]; // Endpoints
    void* driver_data;               // Driver-specific data
} usb_interface_t;

// USB configuration structure
typedef struct {
    uint8_t configuration_value;     // Configuration value
    uint8_t num_interfaces;          // Number of interfaces
    uint16_t total_length;           // Total length
    uint8_t attributes;              // Attributes
    uint8_t max_power;               // Maximum power
    usb_interface_t interfaces[USB_MAX_INTERFACES]; // Interfaces
} usb_configuration_t;

// USB device structure
typedef struct {
    uint8_t device_address;          // Device address
    usb_speed_t speed;               // Device speed
    usb_device_state_t state;         // Device state
    usb_device_descriptor_t descriptor; // Device descriptor
    usb_configuration_t configurations[USB_MAX_CONFIGURATIONS]; // Configurations
    uint8_t num_configurations;      // Number of configurations
    uint8_t active_configuration;    // Active configuration
    uint16_t vendor_id;              // Vendor ID
    uint16_t product_id;             // Product ID
    char manufacturer[64];           // Manufacturer name
    char product[64];                // Product name
    char serial_number[32];          // Serial number
    uint8_t port_number;             // Port number
    uint8_t hub_address;             // Hub address
    uint8_t level;                   // Device level
    void* driver_data;               // Driver-specific data
} usb_device_t;

// USB host controller driver (HCD) structure
typedef struct {
    char name[32];                   // HCD name
    char version[16];                 // HCD version
    uint16_t vendor_id;              // Vendor ID
    uint16_t device_id;              // Device ID
    uint8_t type;                    // HCD type (UHCI/OHCI/EHCI/XHCI)
    uint8_t num_ports;               // Number of ports
    uint32_t base_address;           // Base address
    char (*probe)(uint16_t vendor, uint16_t device); // Probe function
    char (*init)(struct usb_hcd* hcd); // Initialize HCD
    char (*shutdown)(struct usb_hcd* hcd); // Shutdown HCD
    char (*reset_port)(struct usb_hcd* hcd, uint8_t port); // Reset port
    char (*enable_port)(struct usb_hcd* hcd, uint8_t port); // Enable port
    char (*disable_port)(struct usb_hcd* hcd, uint8_t port); // Disable port
    int (*control_transfer)(struct usb_hcd* hcd, uint8_t device_addr, 
                           usb_setup_packet_t* setup, void* data, uint16_t size); // Control transfer
    int (*bulk_transfer)(struct usb_hcd* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                         void* data, uint16_t size); // Bulk transfer
    int (*interrupt_transfer)(struct usb_hcd* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                              void* data, uint16_t size); // Interrupt transfer
    int (*isochronous_transfer)(struct usb_hcd* hcd, uint8_t device_addr, uint8_t endpoint_addr,
                                 void* data, uint16_t size); // Isochronous transfer
} usb_hcd_t;

// USB driver structure
typedef struct {
    char name[32];                   // Driver name
    usb_class_t device_class;         // Device class
    uint8_t device_subclass;         // Device subclass
    uint8_t device_protocol;         // Device protocol
    uint16_t vendor_id;              // Vendor ID (0xFFFF for any)
    uint16_t product_id;             // Product ID (0xFFFF for any)
    char (*probe)(usb_device_t* device); // Probe function
    char (*init)(usb_device_t* device); // Initialize device
    char (*shutdown)(usb_device_t* device); // Shutdown device
    char (*suspend)(usb_device_t* device); // Suspend device
    char (*resume)(usb_device_t* device); // Resume device
    int (*control)(usb_device_t* device, uint8_t request, uint16_t value, 
                   uint16_t index, void* data, uint16_t size); // Control request
} usb_driver_t;

// USB subsystem state
typedef struct {
    usb_device_t devices[USB_MAX_DEVICES]; // USB devices
    usb_hcd_t hcds[8];                // Host controller drivers
    usb_driver_t drivers[32];        // Device drivers
    uint32_t device_count;            // Number of devices
    uint32_t hcd_count;               // Number of HCDs
    uint32_t driver_count;            // Number of drivers
    uint8_t next_device_address;      // Next device address
    uint8_t initialized;              // USB subsystem initialized
    uint8_t running;                  // USB subsystem running
} usb_state_t;

// USB statistics
typedef struct {
    uint32_t devices_connected;      // Devices connected
    uint32_t devices_disconnected;    // Devices disconnected
    uint32_t control_transfers;       // Control transfers
    uint32_t bulk_transfers;          // Bulk transfers
    uint32_t interrupt_transfers;     // Interrupt transfers
    uint32_t isochronous_transfers;   // Isochronous transfers
    uint32_t transfer_errors;         // Transfer errors
    uint32_t bytes_transferred;       // Bytes transferred
} usb_stats_t;

// USB functions
char usb_init(void);
char usb_shutdown(void);
char usb_start(void);
char usb_stop(void);
char usb_update(void);

// Host controller management
char usb_register_hcd(const usb_hcd_t* hcd);
char usb_unregister_hcd(const char* name);
char usb_enumerate_hcds(void);
usb_hcd_t* usb_get_hcd(const char* name);

// Device management
char usb_enumerate_devices(void);
char usb_add_device(uint8_t port, usb_speed_t speed);
char usb_remove_device(uint8_t device_address);
char usb_get_device_list(usb_device_t** devices, uint32_t* count);
usb_device_t* usb_get_device(uint8_t device_address);
char usb_set_device_address(uint8_t device_address, uint8_t new_address);
char usb_set_device_configuration(uint8_t device_address, uint8_t configuration);

// Transfer functions
int usb_control_transfer(uint8_t device_address, usb_setup_packet_t* setup, void* data, uint16_t size);
int usb_bulk_transfer(uint8_t device_address, uint8_t endpoint_addr, void* data, uint16_t size);
int usb_interrupt_transfer(uint8_t device_address, uint8_t endpoint_addr, void* data, uint16_t size);
int usb_isochronous_transfer(uint8_t device_address, uint8_t endpoint_addr, void* data, uint16_t size);

// Driver management
char usb_register_driver(const usb_driver_t* driver);
char usb_unregister_driver(const char* name);
char usb_probe_drivers(usb_device_t* device);
usb_driver_t* usb_find_driver(usb_device_t* device);

// Descriptor functions
char usb_get_device_descriptor(uint8_t device_address, usb_device_descriptor_t* descriptor);
char usb_get_configuration_descriptor(uint8_t device_address, uint8_t config_index, 
                                      usb_configuration_descriptor_t* descriptor);
char usb_get_interface_descriptor(uint8_t device_address, uint8_t config_index, uint8_t interface_index,
                                   usb_interface_descriptor_t* descriptor);
char usb_get_string_descriptor(uint8_t device_address, uint8_t string_index, char* buffer, uint16_t size);

// Utility functions
char usb_parse_descriptor(const uint8_t* data, uint16_t size, uint8_t type, void* descriptor);
const char* usb_get_class_name(usb_class_t class);
const char* usb_get_speed_name(usb_speed_t speed);
const char* usb_get_transfer_type_name(usb_transfer_type_t type);

// Statistics functions
char usb_get_stats(usb_stats_t* stats);
char usb_reset_stats(void);

// Built-in HCDs
extern usb_hcd_t uhci_hcd;
extern usb_hcd_t ohci_hcd;
extern usb_hcd_t ehci_hcd;
extern usb_hcd_t xhci_hcd;

// Built-in drivers
extern usb_driver_t hid_driver;
extern usb_driver_t mass_storage_driver;
extern usb_driver_t hub_driver;

#endif // USB_H
