#ifndef ADVANCED_FS_H
#define ADVANCED_FS_H

#include "types.h"

// Advanced File System types
typedef enum {
    FS_TYPE_EXT4,
    FS_TYPE_FAT32,
    FS_TYPE_NTFS,
    FS_TYPE_UNKNOWN
} fs_type_t;

// Disk device types
typedef enum {
    DISK_TYPE_HDD,
    DISK_TYPE_SSD,
    DISK_TYPE_USB,
    DISK_TYPE_VIRTUAL
} disk_type_t;

// Partition entry structure
typedef struct {
    uint8_t bootable;
    uint8_t start_head;
    uint8_t start_sector;
    uint8_t start_cylinder;
    uint8_t partition_type;
    uint8_t end_head;
    uint8_t end_sector;
    uint8_t end_cylinder;
    uint32_t start_lba;
    uint32_t total_sectors;
} partition_entry_t;

// Disk device structure
typedef struct {
    uint8_t device_id;
    disk_type_t type;
    char model[64];
    uint64_t size_bytes;
    uint32_t sector_size;
    uint64_t total_sectors;
    uint8_t partitions[4];
    uint8_t partition_count;
    uint8_t mounted;
} disk_device_t;

// EXT4 superblock structure (simplified)
typedef struct {
    uint32_t inodes_count;
    uint32_t blocks_count;
    uint32_t free_blocks_count;
    uint32_t free_inodes_count;
    uint32_t first_data_block;
    uint32_t log_block_size;
    uint32_t log_frag_size;
    uint32_t blocks_per_group;
    uint32_t frags_per_group;
    uint32_t inodes_per_group;
    uint32_t mtime;
    uint32_t wtime;
    uint16_t mnt_count;
    uint16_t max_mnt_count;
    uint16_t magic;
    uint16_t state;
    uint16_t errors;
    uint32_t last_check;
    uint32_t checkinterval;
    uint32_t creator_os;
    uint32_t rev_level;
    uint16_t def_resuid;
    uint16_t def_resgid;
    // Extended fields
    uint32_t first_ino;
    uint16_t inode_size;
    uint16_t block_group_nr;
    uint32_t feature_compat;
    uint32_t feature_incompat;
    uint32_t feature_ro_compat;
    char volume_name[16];
    char last_mounted[64];
} ext4_superblock_t;

// FAT32 BIOS Parameter Block (simplified)
typedef struct {
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t num_fats;
    uint16_t root_entries;
    uint16_t total_sectors_16;
    uint8_t media_type;
    uint16_t fat_size_16;
    uint16_t sectors_per_track;
    uint16_t num_heads;
    uint32_t hidden_sectors;
    uint32_t total_sectors_32;
    uint32_t fat_size_32;
    uint16_t ext_flags;
    uint16_t fs_ver;
    uint32_t root_cluster;
    uint16_t fs_info;
    uint16_t backup_boot;
    uint8_t reserved[12];
    uint8_t drive_number;
    uint8_t reserved1;
    uint8_t boot_signature;
    uint32_t volume_id;
    char volume_label[11];
    char fs_type[8];
} fat32_bpb_t;

// NTFS boot sector (simplified)
typedef struct {
    uint8_t jmp[3];
    char oem_id[8];
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t num_fats;
    uint16_t root_entries;
    uint16_t total_sectors_16;
    uint8_t media_type;
    uint16_t fat_size_16;
    uint16_t sectors_per_track;
    uint16_t num_heads;
    uint32_t hidden_sectors;
    uint32_t total_sectors_32;
    uint32_t mft_cluster;
    uint32_t backup_mft_cluster;
    uint8_t clusters_per_mft;
    uint8_t clusters_per_index;
    uint64_t volume_serial;
    uint32_t checksum;
} ntfs_boot_sector_t;

// Volume structure
typedef struct {
    uint8_t volume_id;
    fs_type_t fs_type;
    disk_device_t* disk;
    uint32_t start_lba;
    uint32_t size_sectors;
    char label[32];
    char mount_point[256];
    uint8_t mounted;
    uint8_t read_only;
    union {
        ext4_superblock_t ext4_sb;
        fat32_bpb_t fat32_bpb;
        ntfs_boot_sector_t ntfs_bs;
    } fs_specific;
} volume_t;

// Advanced file operations
typedef struct {
    uint32_t inode;
    char name[256];
    uint64_t size;
    uint32_t mode;
    uint32_t uid;
    uint32_t gid;
    uint64_t atime;
    uint64_t mtime;
    uint64_t ctime;
    uint32_t links;
    uint32_t blocks;
} advanced_file_t;

// Disk I/O operations
typedef struct {
    uint8_t (*read_sector)(uint8_t device_id, uint64_t lba, uint8_t* buffer);
    uint8_t (*write_sector)(uint8_t device_id, uint64_t lba, const uint8_t* buffer);
    uint8_t (*read_multiple)(uint8_t device_id, uint64_t lba, uint8_t* buffer, uint32_t count);
    uint8_t (*write_multiple)(uint8_t device_id, uint64_t lba, const uint8_t* buffer, uint32_t count);
} disk_io_ops_t;

// Function declarations
uint8_t advanced_fs_init(void);
uint8_t disk_detect_devices(void);
uint8_t disk_scan_partitions(uint8_t device_id);
uint8_t volume_mount(uint8_t volume_id, const char* mount_point);
uint8_t volume_unmount(uint8_t volume_id);
fs_type_t detect_filesystem(uint8_t device_id, uint32_t start_lba);

// EXT4 operations
uint8_t ext4_mount(volume_t* volume);
uint8_t ext4_read_file(volume_t* volume, const char* path, void* buffer, uint32_t size);
uint8_t ext4_write_file(volume_t* volume, const char* path, const void* buffer, uint32_t size);
uint8_t ext4_list_directory(volume_t* volume, const char* path, advanced_file_t** files, uint32_t* count);

// FAT32 operations
uint8_t fat32_mount(volume_t* volume);
uint8_t fat32_read_file(volume_t* volume, const char* path, void* buffer, uint32_t size);
uint8_t fat32_write_file(volume_t* volume, const char* path, const void* buffer, uint32_t size);
uint8_t fat32_list_directory(volume_t* volume, const char* path, advanced_file_t** files, uint32_t* count);

// NTFS operations
uint8_t ntfs_mount(volume_t* volume);
uint8_t ntfs_read_file(volume_t* volume, const char* path, void* buffer, uint32_t size);
uint8_t ntfs_write_file(volume_t* volume, const char* path, const void* buffer, uint32_t size);
uint8_t ntfs_list_directory(volume_t* volume, const char* path, advanced_file_t** files, uint32_t* count);

// Disk management functions
uint8_t disk_read_sector(uint8_t device_id, uint64_t lba, uint8_t* buffer);
uint8_t disk_write_sector(uint8_t device_id, uint64_t lba, const uint8_t* buffer);
uint8_t disk_read_multiple(uint8_t device_id, uint64_t lba, uint8_t* buffer, uint32_t count);
uint8_t disk_write_multiple(uint8_t device_id, uint64_t lba, const uint8_t* buffer, uint32_t count);

// Volume management
volume_t* volume_get_by_path(const char* path);
volume_t* volume_get_by_id(uint8_t volume_id);
uint8_t volume_create(const char* device_path, fs_type_t fs_type, const char* label);

// Utility functions
uint8_t fs_check_volume(volume_t* volume);
uint8_t fs_defragment_volume(volume_t* volume);
uint8_t fs_format_volume(volume_t* volume, fs_type_t fs_type);

#endif
