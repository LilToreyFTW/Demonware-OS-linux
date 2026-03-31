/* Demonware-OS File System Implementation - In-Memory File System */
#include "fs.h"
#include "kernel.h"
#include <string.h>

// Global file system state
static fs_state_t fs_state;

// In-memory file storage
static file_t memfs_root;
static file_t* memfs_files = NULL;
static uint32_t memfs_file_count = 0;
static uint32_t memfs_next_inode = 1;

// Helper functions
static uint32_t get_timestamp(void) {
    // Simple timestamp counter (would be real time in production)
    static uint32_t timestamp = 1000000000;
    return timestamp++;
}

static file_t* memfs_find_file(const char* name) {
    file_t* current = &memfs_root;
    
    // Handle root directory
    if (strlen(name) == 1 && name[0] == '/') {
        return current;
    }
    
    // Search in root directory
    file_t* file = current->data;
    while (file) {
        if (strcmp(file->name, name) == 0) {
            return file;
        }
        file = file->next;
    }
    return NULL;
}

static file_t* memfs_create_file(const char* name, file_type_t type, file_permissions_t perms) {
    if (memfs_file_count >= 1000) { // Limit for demo
        return NULL;
    }
    
    file_t* file = (file_t*)malloc(sizeof(file_t));
    if (!file) {
        return NULL;
    }
    
    // Initialize file
    memset(file, 0, sizeof(file_t));
    strcpy(file->name, name);
    file->inode = memfs_next_inode++;
    file->type = type;
    file->perms = perms;
    file->owner_id = 0; // Root user
    file->group_id = 0; // Root group
    file->created_time = get_timestamp();
    file->modified_time = file->created_time;
    file->accessed_time = file->created_time;
    
    if (type == FT_DIRECTORY) {
        file->data = malloc(sizeof(directory_t));
        directory_t* dir = (directory_t*)file->data;
        dir->files = NULL;
        dir->file_count = 0;
        dir->capacity = 100;
    } else {
        file->data = malloc(1024); // 1KB initial data
        memset(file->data, 0, 1024);
        file->size = 0;
    }
    
    // Add to parent directory
    file->parent = &memfs_root;
    file->next = (file_t*)memfs_root.data;
    memfs_root.data = file;
    memfs_file_count++;
    
    return file;
}

// VFS operations implementation
static char memfs_read(file_descriptor_t* fd, void* buffer, uint32_t count) {
    if (!fd || !fd->file || !fd->is_open) {
        return -1;
    }
    
    file_t* file = fd->file;
    if (file->type != FT_REGULAR) {
        return -1;
    }
    
    uint32_t available = file->size - fd->position;
    uint32_t to_read = (count < available) ? count : available;
    
    if (to_read > 0 && buffer) {
        memcpy(buffer, (uint8_t*)file->data + fd->position, to_read);
        fd->position += to_read;
        file->accessed_time = get_timestamp();
    }
    
    return to_read;
}

static char memfs_write(file_descriptor_t* fd, void* buffer, uint32_t count) {
    if (!fd || !fd->file || !fd->is_open) {
        return -1;
    }
    
    file_t* file = fd->file;
    if (file->type != FT_REGULAR) {
        return -1;
    }
    
    // Check if we need to expand the file data buffer
    uint32_t required_size = fd->position + count;
    if (required_size > 1024 && required_size <= 65536) { // Max 64KB
        void* new_data = malloc(required_size);
        if (new_data) {
            memcpy(new_data, file->data, file->size);
            free(file->data);
            file->data = new_data;
        } else {
            return -1;
        }
    }
    
    memcpy((uint8_t*)file->data + fd->position, buffer, count);
    fd->position += count;
    
    if (fd->position > file->size) {
        file->size = fd->position;
        file->modified_time = get_timestamp();
    }
    
    return count;
}

static char memfs_seek(file_descriptor_t* fd, uint32_t position) {
    if (!fd || !fd->file || !fd->is_open) {
        return -1;
    }
    
    fd->position = (position > fd->file->size) ? fd->file->size : position;
    return 0;
}

static char memfs_close(file_descriptor_t* fd) {
    if (!fd) {
        return -1;
    }
    
    fd->is_open = 0;
    fd->file = NULL;
    fd->position = 0;
    return 0;
}

static char memfs_mkdir(const char* path, file_permissions_t perms) {
    // Extract directory name from path
    const char* name = strrchr(path, '/');
    name = name ? name + 1 : path;
    
    if (strlen(name) == 0 || strlen(name) >= 255) {
        return -1;
    }
    
    file_t* dir = memfs_create_file(name, FT_DIRECTORY, perms);
    return dir ? 0 : -1;
}

static char memfs_rmdir(const char* path) {
    const char* name = strrchr(path, '/');
    name = name ? name + 1 : path;
    
    file_t* file = memfs_find_file(name);
    if (!file || file->type != FT_DIRECTORY) {
        return -1;
    }
    
    // Remove from directory listing (simplified)
    file->parent->data = file->next;
    free(file->data);
    free(file);
    memfs_file_count--;
    
    return 0;
}

static char memfs_unlink(const char* path) {
    const char* name = strrchr(path, '/');
    name = name ? name + 1 : path;
    
    file_t* file = memfs_find_file(name);
    if (!file || file->type != FT_REGULAR) {
        return -1;
    }
    
    // Remove from directory listing (simplified)
    file->parent->data = file->next;
    free(file->data);
    free(file);
    memfs_file_count--;
    
    return 0;
}

static char memfs_stat(const char* path, file_t* stat) {
    const char* name = strrchr(path, '/');
    name = name ? name + 1 : path;
    
    file_t* file = memfs_find_file(name);
    if (!file) {
        return -1;
    }
    
    if (stat) {
        memcpy(stat, file, sizeof(file_t));
    }
    
    return 0;
}

// VFS operations structure
static vfs_ops_t memfs_ops = {
    .read = memfs_read,
    .write = memfs_write,
    .seek = memfs_seek,
    .close = memfs_close,
    .mkdir = memfs_mkdir,
    .rmdir = memfs_rmdir,
    .unlink = memfs_unlink,
    .stat = memfs_stat
};

char fs_mount(const char* device, const char* mount_point, vfs_ops_t* ops, void* private_data) {
    mount_point_t* mount = (mount_point_t*)malloc(sizeof(mount_point_t));
    if (!mount) {
        return -1;
    }
    
    strcpy(mount->mount_point, mount_point);
    strcpy(mount->device, device);
    mount->ops = ops;
    mount->private_data = private_data;
    mount->next = fs_state.mounts;
    fs_state.mounts = mount;
    
    kprint("[FS] Mounted ");
    kprint(device);
    kprint(" at ");
    kprint(mount_point);
    kprint("\n");
    
    return 0;
}

char fs_unmount(const char* mount_point) {
    mount_point_t** current = &fs_state.mounts;
    
    while (*current) {
        if (strcmp((*current)->mount_point, mount_point) == 0) {
            mount_point_t* to_remove = *current;
            *current = to_remove->next;
            free(to_remove);
            
            kprint("[FS] Unmounted ");
            kprint(mount_point);
            kprint("\n");
            return 0;
        }
        current = &(*current)->next;
    }
    
    return -1;
}

int fs_open(const char* path, uint32_t flags) {
    // Find free file descriptor
    int fd = -1;
    for (int i = 0; i < 256; i++) {
        if (!fs_state.fds[i].is_open) {
            fd = i;
            break;
        }
    }
    
    if (fd == -1) {
        return -1; // No free descriptors
    }
    
    // Find the file
    const char* name = strrchr(path, '/');
    name = name ? name + 1 : path;
    
    file_t* file = memfs_find_file(name);
    if (!file) {
        return -1;
    }
    
    // Initialize file descriptor
    fs_state.fds[fd].file = file;
    fs_state.fds[fd].position = 0;
    fs_state.fds[fd].flags = flags;
    fs_state.fds[fd].is_open = 1;
    
    return fd;
}

int fs_close(int fd) {
    if (fd < 0 || fd >= 256 || !fs_state.fds[fd].is_open) {
        return -1;
    }
    
    return fs_state.fds[fd].file->parent->ops->close(&fs_state.fds[fd]);
}

int fs_read(int fd, void* buffer, uint32_t count) {
    if (fd < 0 || fd >= 256 || !fs_state.fds[fd].is_open) {
        return -1;
    }
    
    return fs_state.fds[fd].file->parent->ops->read(&fs_state.fds[fd], buffer, count);
}

int fs_write(int fd, void* buffer, uint32_t count) {
    if (fd < 0 || fd >= 256 || !fs_state.fds[fd].is_open) {
        return -1;
    }
    
    return fs_state.fds[fd].file->parent->ops->write(&fs_state.fds[fd], buffer, count);
}

int fs_seek(int fd, uint32_t position) {
    if (fd < 0 || fd >= 256 || !fs_state.fds[fd].is_open) {
        return -1;
    }
    
    return fs_state.fds[fd].file->parent->ops->seek(&fs_state.fds[fd], position);
}

int fs_mkdir(const char* path, file_permissions_t perms) {
    return memfs_mkdir(path, perms);
}

int fs_rmdir(const char* path) {
    return memfs_rmdir(path);
}

int fs_unlink(const char* path) {
    return memfs_unlink(path);
}

int fs_stat(const char* path, file_t* stat) {
    return memfs_stat(path, stat);
}

int fs_readdir(const char* path, file_t** files, uint32_t* count) {
    const char* name = strrchr(path, '/');
    name = name ? name + 1 : path;
    
    file_t* dir = memfs_find_file(name);
    if (!dir || dir->type != FT_DIRECTORY) {
        return -1;
    }
    
    directory_t* directory = (directory_t*)dir->data;
    *files = directory->files;
    *count = directory->file_count;
    
    return 0;
}

char* fs_getcwd(char* buffer, uint32_t size) {
    if (buffer && size > 0) {
        uint32_t len = strlen(fs_state.current_path);
        uint32_t to_copy = (len < size - 1) ? len : size - 1;
        memcpy(buffer, fs_state.current_path, to_copy);
        buffer[to_copy] = '\0';
    }
    return fs_state.current_path;
}

int fs_chdir(const char* path) {
    if (strlen(path) >= sizeof(fs_state.current_path) - 1) {
        return -1;
    }
    
    strcpy(fs_state.current_path, path);
    return 0;
}
