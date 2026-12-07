/*
 * ndrOS x86-64 in-memory VFS.
 * There is no disk backend yet, so operations that would change data fail
 * honestly instead of pretending to succeed.
 */

#include <stdint.h>

#include "filesystem.h"

static int root_mounted = 0;

int filesystem_init(void) {
    root_mounted = 1;
    return 0;
}

void filesystem_mount_root(void) {
    (void)filesystem_init();
}

int fs_create(const char *filename, uint32_t mode) {
    (void)filename;
    (void)mode;
    return -1;
}

file_handle_t *fs_open(const char *filename, int mode) {
    (void)filename;
    (void)mode;
    return 0;
}

int fs_close(file_handle_t *handle) {
    (void)handle;
    return -1;
}

int fs_read(file_handle_t *handle, void *buffer, uint32_t size) {
    (void)handle;
    (void)buffer;
    (void)size;
    return -1;
}

int fs_write(file_handle_t *handle, const void *buffer, uint32_t size) {
    (void)handle;
    (void)buffer;
    (void)size;
    return -1;
}

int fs_list_dir(const char *path, file_entry_t *entries, int max_entries) {
    if (!root_mounted || path == 0 || path[0] != '/' || path[1] != '\0') {
        return -1;
    }
    (void)entries;
    (void)max_entries;
    return 0;
}

int fs_mkdir(const char *path) {
    (void)path;
    return -1;
}

int fs_remove(const char *path) {
    (void)path;
    return -1;
}

file_info_t *fs_stat(const char *path) {
    (void)path;
    return 0;
}
