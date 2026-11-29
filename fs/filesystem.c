/*
 * ndrOS File System
 * VFS and filesystem operations
 */

#include "filesystem.h"

/* The current VFS has an empty, volatile root and no disk backend. */
static int root_mounted = 0;

/* Initialize filesystem */
int filesystem_init(void) {
    root_mounted = 1;
    return 0;
}

void filesystem_mount_root(void) {
    filesystem_init();
}

/* Create file */
int fs_create(const char *filename, uint32_t mode) {
    (void)filename;
    (void)mode;
    return -1;
}

/* Open file */
file_handle_t *fs_open(const char *filename, int mode) {
    (void)filename;
    (void)mode;
    return NULL;
}

/* Close file */
int fs_close(file_handle_t *handle) {
    (void)handle;
    return -1;
}

/* Read from file */
int fs_read(file_handle_t *handle, void *buffer, uint32_t size) {
    (void)handle;
    (void)buffer;
    (void)size;
    return -1;
}

/* Write to file */
int fs_write(file_handle_t *handle, const void *buffer, uint32_t size) {
    (void)handle;
    (void)buffer;
    (void)size;
    return -1;
}

/* List directory */
int fs_list_dir(const char *path, file_entry_t *entries, int max_entries) {
    if (!root_mounted || path == NULL || path[0] != '/' || path[1] != '\0') {
        return -1;
    }
    (void)entries;
    (void)max_entries;
    return 0;
}

/* Create directory */
int fs_mkdir(const char *path) {
    (void)path;
    return -1;
}

/* Remove file */
int fs_remove(const char *path) {
    (void)path;
    return -1;
}



/* Get file info */
file_info_t *fs_stat(const char *path) {
    (void)path;
    return NULL;
}
