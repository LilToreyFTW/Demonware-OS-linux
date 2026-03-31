/* Demonware-OS Kernel Main */
#include "types.h"
#include "graphics.h"
#include "kernel.h"
#include "fs.h"
#include "setup.h"
#include "cli.h"
#include "monitor.h"
#include "network.h"
#include "package.h"
#include "gui.h"
#include "audio.h"
#include "usb.h"
#include "advanced_fs.h"
#include "multiuser.h"
#include "virtualization.h"
#include "steam.h"

// VGA text mode constants
#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

// VGA colors
enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15,
};

static uint16_t* vga_buffer = (uint16_t*)VGA_MEMORY;
static size_t vga_row = 0;
static size_t vga_column = 0;
static uint8_t vga_color = VGA_COLOR_LIGHT_GREY | VGA_COLOR_BLACK << 4;

// External functions
extern void desktop_init(void);
extern void boot_screen_show_logo(void);
extern void boot_screen_show_loading(void);
extern char kernel_init(void);
extern char kernel_add_proc(process_t new_proc);
extern void kernel_loop(void);
extern void kernel_clock(void);
extern char driver_controller_init(void);
extern char driver_load(char drv_id);
extern char processes_init_demo(void);
extern char interrupt_init(void);
extern char security_init(void);
extern char rt_monitor_init(void);
extern void rt_monitor_update(void);
extern void security_show_main_window(void);
extern char security_handle_input(uint8_t input);
extern char fs_init(void);
extern int fs_mkdir(const char* path, file_permissions_t perms);
extern int fs_open(const char* path, uint32_t flags);
extern int fs_close(int fd);
extern int fs_read(int fd, void* buffer, uint32_t count);
extern int fs_write(int fd, void* buffer, uint32_t count);
extern int fs_stat(const char* path, file_t* stat);
extern int fs_readdir(const char* path, file_t** files, uint32_t* count);
extern char* fs_getcwd(char* buffer, uint32_t size);
extern int fs_chdir(const char* path);
extern char setup_init(void);
extern char setup_wizard_start(void);
extern char setup_wizard_next(void);
extern char setup_wizard_prev(void);
extern char setup_wizard_select_option(int option);
extern char cli_init(void);
extern char cli_start_shell(void);
extern char monitor_init(void);
extern char monitor_start(void);
extern char net_init(void);
extern char net_start(void);
extern char pkg_init(void);
extern char pkg_sync_repositories(void);
extern char gui_init(void);
extern char gui_start(void);
extern char gui_render(void);
extern char audio_init(void);
extern char audio_start(void);
extern char usb_init(void);
extern char usb_start(void);

// Advanced file system functions
extern char advanced_fs_init(void);
extern char disk_detect_devices(void);
extern char volume_mount(uint8_t volume_id, const char* mount_point);

// Multi-user system functions
extern char multiuser_init(void);
extern char login_manager_init(void);
extern char login_attempt(const char* username, const char* password, const char* terminal, const char* ip_address);

// Virtualization functions
extern char virtualization_init(void);
extern char hypervisor_detect(void);
extern uint32_t vm_create(const vm_config_t* config);
extern uint32_t container_create(const container_config_t* config);

// Steam functions
extern char steam_init(void);
extern char steam_login(const char* username, const char* password);
extern char steam_connect(void);

// Global symbols for linker
extern uint8_t* heap_start;
extern uint8_t* heap_end;
extern uint8_t* _start;
extern uint8_t* _end;
extern uint8_t* kernel_start;
extern uint32_t kernel_size;
extern process_t pool[POOL_SIZE];
extern char start, end;

// Define missing global symbols
uint8_t* heap_start = (uint8_t*)0x10000000; // 256MB mark
uint8_t* heap_end = (uint8_t*)0x10000000;
uint8_t* kernel_start = (uint8_t*)0x100000; // 1MB mark
uint32_t kernel_size = 0x100000; // 1MB kernel size
uint8_t* _end = (uint8_t*)0x200000; // End of kernel
process_t pool[POOL_SIZE];
char start = 0, end = 0;

// Define the NVIDIA RTX lookup table
const struct {
    uint16_t device_id;
    const char* name;
    uint32_t vram_gb_approx;
} nvidia_rtx_lookup[] = {
    {0x2684, "GeForce RTX 4090", 24},
    {0x2704, "GeForce RTX 4080", 16},
    // Add more entries as needed
};

const size_t nvidia_rtx_lookup_size = sizeof(nvidia_rtx_lookup) / sizeof(nvidia_rtx_lookup[0]);

// Basic string functions for freestanding environment
size_t strlen(const char* s) {
    size_t len = 0;
    while (s[len]) len++;
    return len;
}

void* memcpy(void* dest, const void* src, size_t n) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    while (n--) *d++ = *s++;
    return dest;
}

void* memset(void* s, int c, size_t n) {
    uint8_t* p = (uint8_t*)s;
    while (n--) *p++ = (uint8_t)c;
    return s;
}

int sprintf(char* str, const char* format, ...) {
    // Very basic sprintf implementation - only handles %d for now
    const char* p = format;
    char* s = str;
    int len = 0;
    
    while (*p) {
        if (*p == '%' && *(p+1) == 'd') {
            // Handle %d - this is a simplified version
            *s++ = '0'; // Placeholder
            len++;
            p += 2;
        } else {
            *s++ = *p++;
            len++;
        }
    }
    *s = '\0';
    return len;
}

// Forward declarations for VGA functions
void vga_clear_screen(void);
void vga_set_color(uint8_t color);
void vga_print_at(const char* str, uint8_t x, uint8_t y);

// Shutdown and restart functions
void kernel_shutdown(void) {
    // Clear screen and show shutdown message
    vga_clear_screen();
    vga_set_color(0x0F); // White on black
    vga_print_at("Demonware-OS Shutting Down...", 0, 0);
    vga_print_at("System will power off now.", 0, 1);
    
    // Disable interrupts
    asm volatile("cli");
    
    // Power off using ACPI if available, otherwise halt
    // For now, just halt the CPU
    asm volatile("hlt");
    
    // Infinite loop to prevent execution
    while (1) {
        asm volatile("hlt");
    }
}

void kernel_restart(void) {
    // Clear screen and show restart message
    vga_clear_screen();
    vga_set_color(0x0F); // White on black
    vga_print_at("Demonware-OS Restarting...", 0, 0);
    vga_print_at("System will restart now.", 0, 1);
    
    // Disable interrupts
    asm volatile("cli");
    
    // For now, just halt - proper restart would require ACPI or triple fault
    asm volatile("hlt");
    
    // Infinite loop
    while (1) {
        asm volatile("hlt");
    }
}

void kernel_power_off(void) {
    kernel_shutdown(); // Alias for shutdown
}

void kernel_reboot(void) {
    kernel_restart(); // Alias for restart
}

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg) {
    return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t) uc | (uint16_t) color << 8;
}

static void vga_putentryat(char c, uint8_t color, size_t x, size_t y) {
    const size_t index = y * VGA_WIDTH + x;
    vga_buffer[index] = vga_entry(c, color);
}

static void vga_scroll() {
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t src_index = y * VGA_WIDTH + x;
            const size_t dst_index = (y + 1) * VGA_WIDTH + x;
            vga_buffer[dst_index] = vga_buffer[src_index];
        }
    }
    
    // Clear last line
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
        vga_buffer[index] = vga_entry(' ', vga_color);
    }
}

static void vga_putchar(char c) {
    if (c == '\n') {
        vga_column = 0;
        if (++vga_row == VGA_HEIGHT) {
            vga_row = VGA_HEIGHT - 1;
            vga_scroll();
        }
        return;
    }
    
    vga_putentryat(c, vga_color, vga_column, vga_row);
    if (++vga_column == VGA_WIDTH) {
        vga_column = 0;
        if (++vga_row == VGA_HEIGHT) {
            vga_row = VGA_HEIGHT - 1;
            vga_scroll();
        }
    }
}

void vga_clear_screen(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_color);
        }
    }
    vga_column = 0;
    vga_row = 0;
}

void vga_set_color(uint8_t color) {
    vga_color = color;
}

void vga_print_at(const char* str, uint8_t x, uint8_t y) {
    size_t start_index = y * VGA_WIDTH + x;
    
    for (size_t i = 0; str[i] != '\0' && (start_index + i) < (VGA_WIDTH * VGA_HEIGHT); i++) {
        vga_buffer[start_index + i] = vga_entry(str[i], vga_color);
    }
}

void kprint(const char* str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        vga_putchar(str[i]);
    }
}

void kmain(void) {
    // Simple debug - write to VGA text mode
    *((uint16_t*)0xB8002) = 0x0742;  // 'B' in white on black
    
    // Initialize setup system first
    setup_init();
    *((uint16_t*)0xB8004) = 0x0743;  // 'C' in white on black
    
    // Check if setup is needed
    // For demo, always show setup wizard
    setup_wizard_start();
    *((uint16_t*)0xB8006) = 0x0744;  // 'D' in white on black
    
    // Initialize kernel core systems
    kernel_init();
    *((uint16_t*)0xB8008) = 0x0745;  // 'E' in white on black
    
    interrupt_init();
    *((uint16_t*)0xB8006) = 0x0744;  // 'D' in white on black
    
    driver_controller_init();
    *((uint16_t*)0xB8008) = 0x0745;  // 'E' in white on black
    
    // Load essential drivers
    driver_load(DRV_TIMER);
    *((uint16_t*)0xB800A) = 0x0746;  // 'F' in white on black
    
    driver_load(DRV_GRAPHICS);
    *((uint16_t*)0xB800C) = 0x0747;  // 'G' in white on black
    
    driver_load(DRV_KEYBOARD);
    *((uint16_t*)0xB800E) = 0x0748;  // 'H' in white on black
    
    driver_load(DRV_CONSOLE);
    *((uint16_t*)0xB8010) = 0x0749;  // 'I' in white on black
    
    // Initialize hardware detection
    hw_detect_init();
    *((uint16_t*)0xB8012) = 0x074A;  // 'J' in white on black
    
    hw_print_ram_info();
    *((uint16_t*)0xB8014) = 0x074B;  // 'K' in white on black
    
    hw_print_storage_info();
    *((uint16_t*)0xB8016) = 0x074C;  // 'L' in white on black
    
    // Initialize network stack
    net_init();
    *((uint16_t*)0xB801C) = 0x074A;  // 'J' in white on black
    
    // Initialize package manager
    pkg_init();
    *((uint16_t*)0xB8020) = 0x074C;  // 'L' in white on black
    
    // Sync package repositories
    pkg_sync_repositories();
    *((uint16_t*)0xB8022) = 0x074D;  // 'M' in white on black
    
    // Initialize GUI system
    gui_init();
    *((uint16_t*)0xB8024) = 0x074E;  // 'N' in white on black
    
    // Start GUI desktop
    gui_start();
    *((uint16_t*)0xB8026) = 0x074F;  // 'O' in white on black
    
    // Render initial GUI
    gui_render();
    *((uint16_t*)0xB8028) = 0x0750;  // 'P' in white on black
    
    // Initialize audio subsystem
    audio_init();
    *((uint16_t*)0xB802A) = 0x0751;  // 'Q' in white on black
    
    // Start audio services
    audio_start();
    *((uint16_t*)0xB802C) = 0x0752;  // 'R' in white on black
    
    // Initialize USB subsystem
    usb_init();
    *((uint16_t*)0xB802E) = 0x0753;  // 'S' in white on black
    
    // Start USB services
    usb_start();
    *((uint16_t*)0xB8030) = 0x0754;  // 'T' in white on black
    
    // Initialize advanced file system
    advanced_fs_init();
    *((uint16_t*)0xB8032) = 0x0755;  // 'U' in white on black
    
    // Mount default volumes
    volume_mount(0, "/");
    volume_mount(1, "/data");
    *((uint16_t*)0xB8034) = 0x0756;  // 'V' in white on black
    
    // Initialize multi-user system
    multiuser_init();
    *((uint16_t*)0xB8036) = 0x0757;  // 'W' in white on black
    
    // Initialize login manager
    login_manager_init();
    *((uint16_t*)0xB8038) = 0x0758;  // 'X' in white on black
    
    // Perform automatic login for demo
    login_attempt("root", "admin123", "tty1", "127.0.0.1");
    *((uint16_t*)0xB803A) = 0x0759;  // 'Y' in white on black
    
    // Initialize virtualization system
    virtualization_init();
    *((uint16_t*)0xB803C) = 0x075A;  // 'Z' in white on black
    
    // Detect hypervisor
    hypervisor_detect();
    *((uint16_t*)0xB803E) = 0x0741;  // 'A' in white on black
    
    // Create demo VM
    vm_config_t demo_vm = {0};
    demo_vm.cpu_cores = 2;
    demo_vm.memory_mb = 2048;
    demo_vm.disk_size_gb = 20;
    strcpy(demo_vm.name, "Demo-VM");
    strcpy(demo_vm.boot_device, "hdd");
    vm_create(&demo_vm);
    *((uint16_t*)0xB8040) = 0x0742;  // 'B' in white on black
    
    // Create demo container
    container_config_t demo_container = {0};
    strcpy(demo_container.name, "Demo-Container");
    strcpy(demo_container.image, "demonware/base");
    demo_container.cpu_limit = 25;
    demo_container.memory_limit_mb = 512;
    strcpy(demo_container.command, "/bin/sh");
    container_create(&demo_container);
    *((uint16_t*)0xB8042) = 0x0743;  // 'C' in white on black
    
    // Initialize Steam client
    steam_init();
    *((uint16_t*)0xB8044) = 0x0744;  // 'D' in white on black
    
    // Auto-login to Steam
    steam_login("DemonwareUser", "steam123");
    steam_connect();
    *((uint16_t*)0xB8046) = 0x0745;  // 'E' in white on black
    
    // Initialize security and monitoring
    security_init();
    *((uint16_t*)0xB8018) = 0x074D;  // 'M' in white on black
    
    rt_monitor_init();
    *((uint16_t*)0xB801A) = 0x074E;  // 'N' in white on black
    
    // Initialize demo processes
    processes_init_demo();
    *((uint16_t*)0xB801C) = 0x074F;  // 'O' in white on black
    
    // Display boot message on graphics
    boot_screen_show_logo();
    *((uint16_t*)0xB801E) = 0x0750;  // 'P' in white on black
    
    // Simulate loading
    for (int i = 0; i < 3; i++) {
        boot_screen_show_loading();
        *((uint16_t*)0xB8020) = 0x0751;  // 'Q' in white on black
        // Simple delay (would be proper timer in real OS)
        for (volatile int j = 0; j < 1000000; j++);
    }
    
    // Start security monitoring
    rt_monitor_update();
    
    // Initialize desktop environment
    desktop_init();
    
    // Main OS loop with security integration
    for (;;) {
        // Update real-time monitoring
        rt_monitor_update();
        
        // Handle security input (if security UI is visible)
        // This would integrate with keyboard driver
        // For now, we'll just check for ESC key to toggle security UI
        // security_handle_input(27); // ESC key
        
        // Cooperative scheduling with security checks
        kernel_loop();
        
        // Small delay for cooperative multitasking
        for (volatile int i = 0; i < 1000; i++);
    }
}
