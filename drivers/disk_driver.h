/*
 * ndrOS Disk Driver Header
 * Disk access and storage definitions
 */

#ifndef DISK_DRIVER_H
#define DISK_DRIVER_H

#include "../kernel/kernel.h"

typedef struct {
    uint32_t total_sectors;
    uint16_t sectors_per_track;
    uint16_t heads;
    uint16_t cylinders;
    int status;
} disk_info_t;

/* Disk operations */
int disk_init(void);
int disk_read(uint32_t lba, uint16_t count, void *buffer);
int disk_write(uint32_t lba, uint16_t count, const void *buffer);
disk_info_t *disk_get_info(void);
int disk_wait_ready(void);

#endif /* DISK_DRIVER_H */
