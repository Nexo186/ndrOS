/*
 * ndrOS x86-64 in-memory VFS interface.
 * The current implementation has an empty, volatile root and no disk backend.
 */

#ifndef NDROS_X86_64_FILESYSTEM_H
#define NDROS_X86_64_FILESYSTEM_H

#include <stdint.h>

#define FILE_TYPE_REGULAR   0
#define FILE_TYPE_DIRECTORY 1
#define FILE_TYPE_DEVICE    2

#define FILE_MODE_READ  1
#define FILE_MODE_WRITE 2
#define FILE_MODE_RW    3

typedef struct {
    uint32_t size;
    int type;
    uint32_t created;
    uint32_t modified;
} file_info_t;

typedef struct {
    uint32_t inode_number;
    char name[256];
    uint32_t type;
} file_entry_t;

typedef struct {
    uint32_t inode_number;
    uint32_t offset;
    int mode;
    void *inode;
} file_handle_t;

int filesystem_init(void);
void filesystem_mount_root(void);

int fs_create(const char *filename, uint32_t mode);
file_handle_t *fs_open(const char *filename, int mode);
int fs_close(file_handle_t *handle);
int fs_read(file_handle_t *handle, void *buffer, uint32_t size);
int fs_write(file_handle_t *handle, const void *buffer, uint32_t size);
int fs_remove(const char *path);
file_info_t *fs_stat(const char *path);
int fs_list_dir(const char *path, file_entry_t *entries, int max_entries);
int fs_mkdir(const char *path);

#endif /* NDROS_X86_64_FILESYSTEM_H */
