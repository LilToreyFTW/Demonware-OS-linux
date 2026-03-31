/* Demonware-OS File System - Real Working Implementation */
#ifndef FS_H
#define FS_H

#include "types.h"

// File types
typedef enum {
    FT_REGULAR = 1,
    FT_DIRECTORY = 2,
    FT_DEVICE = 3,
    FT_SYMLINK = 4
} file_type_t;

// File permissions
typedef enum {
    PERM_READ = 0x1,
    PERM_WRITE = 0x2,
    PERM_EXECUTE = 0x4,
    PERM_OWNER_READ = 0x8,
    PERM_OWNER_WRITE = 0x10,
    PERM_OWNER_EXECUTE = 0x20
} file_permissions_t;

// File structure
typedef struct file {
    char name[256];              // File name
    uint32_t size;             // File size in bytes
    uint32_t inode;            // Inode number
    file_type_t type;          // File type
    file_permissions_t perms;     // File permissions
    uint32_t owner_id;         // Owner user ID
    uint32_t group_id;         // Group ID
    uint32_t created_time;      // Creation timestamp
    uint32_t modified_time;     // Modification timestamp
    uint32_t accessed_time;     // Access timestamp
    void* data;                // File data (for in-memory files)
    struct file* parent;        // Parent directory
    struct file* next;          // Next file in directory
} file_t;

// Directory structure
typedef struct directory {
    file_t* files;             // List of files in directory
    uint32_t file_count;       // Number of files
    uint32_t capacity;         // Maximum files in directory
} directory_t;

// File descriptor structure
typedef struct {
    file_t* file;              // Pointer to open file
    uint32_t position;         // Current read/write position
    uint32_t flags;           // Open flags (read/write/append)
    uint8_t is_open;          // File is open
} file_descriptor_t;

// VFS operations structure
typedef struct {
    char (*read)(file_descriptor_t* fd, void* buffer, uint32_t count);
    char (*write)(file_descriptor_t* fd, void* buffer, uint32_t count);
    char (*seek)(file_descriptor_t* fd, uint32_t position);
    char (*close)(file_descriptor_t* fd);
    char (*mkdir)(const char* path, file_permissions_t perms);
    char (*rmdir)(const char* path);
    char (*unlink)(const char* path);
    char (*stat)(const char* path, file_t* stat);
} vfs_ops_t;

// VFS mount point structure
typedef struct {
    char mount_point[256];      // Mount path
    char device[64];           // Device name
    vfs_ops_t* ops;            // File system operations
    void* private_data;         // File system private data
    struct mount* next;        // Next mount point
} mount_point_t;

// Global file system state
typedef struct {
    mount_point_t* mounts;       // List of mount points
    file_descriptor_t fds[256];  // File descriptor table
    uint32_t current_dir;       // Current working directory inode
    char current_path[512];     // Current working directory path
} fs_state_t;

// File system functions
char fs_init(void);
char fs_mount(const char* device, const char* mount_point, vfs_ops_t* ops, void* private_data);
char fs_unmount(const char* mount_point);
int fs_open(const char* path, uint32_t flags);
int fs_close(int fd);
int fs_read(int fd, void* buffer, uint32_t count);
int fs_write(int fd, void* buffer, uint32_t count);
int fs_seek(int fd, uint32_t position);
int fs_mkdir(const char* path, file_permissions_t perms);
int fs_rmdir(const char* path);
int fs_unlink(const char* path);
int fs_stat(const char* path, file_t* stat);
int fs_readdir(const char* path, file_t** files, uint32_t* count);
char* fs_getcwd(char* buffer, uint32_t size);
int fs_chdir(const char* path);

// External VFS operations
extern vfs_ops_t memfs_ops;

#endif // FS_H
