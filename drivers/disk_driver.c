/*
 * ndrOS Disk Driver
 * IDE/SATA disk access
 */

#include "disk_driver.h"

#define PRIMARY_DATA 0x1F0
#define PRIMARY_ERROR 0x1F1
#define PRIMARY_COUNT 0x1F2
#define PRIMARY_LBA_LOW 0x1F3
#define PRIMARY_LBA_MID 0x1F4
#define PRIMARY_LBA_HIGH 0x1F5
#define PRIMARY_DEVICE 0x1F6
#define PRIMARY_STATUS 0x1F7
#define PRIMARY_COMMAND 0x1F7

/* Disk states */
#define DISK_IDLE 0
#define DISK_BUSY 1
#define DISK_READY 2
#define DISK_ERROR 3

typedef struct {
    int status;
    int sectors_read;
    int sectors_written;
} disk_state_t;

static disk_state_t disk_state = {0, 0, 0};

/* Initialize disk driver */
int disk_init(void) {
    disk_state.status = DISK_READY;
    return 0;
}

/* Read sectors from disk */
int disk_read(uint32_t lba, uint16_t count, void *buffer) {
    if (disk_state.status != DISK_READY) {
        return -1;
    }
    
    disk_state.status = DISK_BUSY;
    
    /* Issue read command */
    uint8_t device_register = 0xE0 | ((lba >> 24) & 0x0F);
    
    /* Placeholder: actual implementation would use I/O ports */
    
    disk_state.status = DISK_READY;
    disk_state.sectors_read += count;
    
    return count;
}

/* Write sectors to disk */
int disk_write(uint32_t lba, uint16_t count, const void *buffer) {
    if (disk_state.status != DISK_READY) {
        return -1;
    }
    
    disk_state.status = DISK_BUSY;
    
    /* Issue write command */
    uint8_t device_register = 0xE0 | ((lba >> 24) & 0x0F);
    
    /* Placeholder: actual implementation would use I/O ports */
    
    disk_state.status = DISK_READY;
    disk_state.sectors_written += count;
    
    return count;
}

/* Get disk information */
disk_info_t *disk_get_info(void) {
    static disk_info_t info = {
        .total_sectors = 41943040,  /* ~20 GB */
        .sectors_per_track = 63,
        .heads = 255,
        .cylinders = 2610,
        .status = DISK_READY
    };
    
    return &info;
}

/* Wait for disk ready */
int disk_wait_ready(void) {
    int timeout = 10000;
    
    while (timeout > 0) {
        if (disk_state.status == DISK_READY) {
            return 0;
        }
        timeout--;
    }
    
    return -1;
}
