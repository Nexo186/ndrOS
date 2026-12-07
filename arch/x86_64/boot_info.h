/*
 * ndrOS x86-64 boot information adapter.
 *
 * Limine structures stay in this module; the rest of the kernel sees only
 * boot_info_t with copied, validated values.
 */

#ifndef NDROS_X86_64_BOOT_INFO_H
#define NDROS_X86_64_BOOT_INFO_H

#include <stdint.h>

typedef struct {
    int framebuffer_available;
    void *framebuffer_address;
    uint64_t framebuffer_width;
    uint64_t framebuffer_height;
    uint64_t framebuffer_pitch;
    uint16_t framebuffer_bpp;
    uint8_t red_mask_size;
    uint8_t red_mask_shift;
    uint8_t green_mask_size;
    uint8_t green_mask_shift;
    uint8_t blue_mask_size;
    uint8_t blue_mask_shift;

    uint64_t hhdm_offset;

    uint64_t memmap_entry_count;
    uint64_t usable_bytes;
    uint64_t total_bytes;

    char bootloader_name[64];
    char bootloader_version[64];
} boot_info_t;

/* Returns 0 on success, -1 if the boot protocol revision is unsupported. */
int boot_info_init(boot_info_t *info);

/* Debug helper: print the raw memory map (Limine types stay in the adapter). */
void boot_info_dump_memmap(void);

#endif /* NDROS_X86_64_BOOT_INFO_H */
