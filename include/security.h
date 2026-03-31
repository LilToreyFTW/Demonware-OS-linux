/* Demonware-OS Security System */
#ifndef SECURITY_H
#define SECURITY_H

#include "types.h"

// Security threat levels
typedef enum {
    THREAT_NONE = 0,
    THREAT_LOW = 1,
    THREAT_MEDIUM = 2,
    THREAT_HIGH = 3,
    THREAT_CRITICAL = 4
} threat_level_t;

// Threat types
typedef enum {
    THREAT_VIRUS = 0,
    THREAT_TROJAN = 1,
    THREAT_WORM = 2,
    THREAT_RANSOMWARE = 3,
    THREAT_ROOTKIT = 4,
    THREAT_BACKDOOR = 5,
    THREAT_SPYWARE = 6,
    THREAT_KEYLOGGER = 7,
    THREAT_ADWARE = 8,
    THREAT_UNKNOWN = 9
} threat_type_t;

// Security event structure
typedef struct {
    threat_type_t type;
    threat_level_t level;
    uint32_t timestamp;
    char description[128];
    char file_path[256];
    uint32_t file_hash;
    uint8_t action_taken;
} security_event_t;

// Protection status
typedef struct {
    uint8_t real_time_protection:1;
    uint8_t memory_protection:1;
    uint8_t kernel_integrity:1;
    uint8_t anti_tampering:1;
    uint8_t intrusion_prevention:1;
    uint8_t secure_boot:1;
    uint8_t behavior_analysis:1;
    uint8_t file_scanning:1;
    uint8_t network_protection:1;
    uint8_t ransomware_protection:1;
} protection_status_t;

// Security functions
char security_init(void);
char security_scan_memory(void);
char security_scan_processes(void);
char security_check_kernel_integrity(void);
char security_detect_tampering(void);
char security_prevent_intrusion(void);
char security_enforce_secure_boot(void);
char security_scan_files(const char* path);
char security_scan_network(void);
char security_protect_against_ransomware(void);
void security_log_event(security_event_t* event);
void security_update_protection_status(void);
protection_status_t* security_get_protection_status(void);
security_event_t* security_get_events(uint16_t* count);
void security_show_main_window(void);
char security_handle_input(uint8_t input);

// Security constants
#define MAX_SECURITY_EVENTS 100
#define MEMORY_CHECKSUM_SIZE 32
#define KERNEL_SIGNATURE_SIZE 32

#endif // SECURITY_H
