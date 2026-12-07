/*
 * ndrOS x86-64 boot information adapter.
 *
 * All Limine requests live here, delimited by the protocol's start/end
 * markers. boot_info_init() validates the base revision and copies the
 * pieces the kernel needs into boot_info_t.
 */

#include <stdint.h>

#include "boot_info.h"
#include "kernel.h"
#include "limine.h"

/* ---- Limine protocol requests ------------------------------------------ */

__attribute__((section(".limine_requests_start"), used))
static volatile uint64_t limine_requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((section(".limine_requests"), used))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((section(".limine_requests"), used))
static volatile struct limine_bootloader_info_request bootloader_info_request = {
    .id = LIMINE_BOOTLOADER_INFO_REQUEST_ID,
    .revision = 0
};

__attribute__((section(".limine_requests"), used))
static volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0
};

__attribute__((section(".limine_requests"), used))
static volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST_ID,
    .revision = 0
};

__attribute__((section(".limine_requests"), used))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

__attribute__((section(".limine_requests_end"), used))
static volatile uint64_t limine_requests_end[] = LIMINE_REQUESTS_END_MARKER;

/* ---- Helpers ----------------------------------------------------------- */

static void zero_info(boot_info_t *info) {
    uint8_t *bytes = (uint8_t *)info;
    for (uint64_t i = 0; i < sizeof(*info); i++) {
        bytes[i] = 0;
    }
}

static void copy_string(char *dst, uint64_t dst_size, const char *src) {
    uint64_t i = 0;
    if (src != 0) {
        while (src[i] != '\0' && i + 1 < dst_size) {
            dst[i] = src[i];
            i++;
        }
    }
    dst[i] = '\0';
}

/* ---- Public API -------------------------------------------------------- */

int boot_info_init(boot_info_t *info) {
    if (info == 0) {
        return -1;
    }
    zero_info(info);

    if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
        return -1;
    }

    const struct limine_bootloader_info_response *loader = bootloader_info_request.response;
    if (loader != 0) {
        copy_string(info->bootloader_name, sizeof(info->bootloader_name), loader->name);
        copy_string(info->bootloader_version, sizeof(info->bootloader_version), loader->version);
    }

    const struct limine_hhdm_response *hhdm = hhdm_request.response;
    if (hhdm != 0) {
        info->hhdm_offset = hhdm->offset;
    }

    const struct limine_memmap_response *memmap = memmap_request.response;
    if (memmap != 0) {
        info->memmap_entry_count = memmap->entry_count;
        for (uint64_t i = 0; i < memmap->entry_count; i++) {
            const struct limine_memmap_entry *entry = memmap->entries[i];
            if (entry == 0) {
                continue;
            }
            info->total_bytes += entry->length;
            if (entry->type == LIMINE_MEMMAP_USABLE) {
                info->usable_bytes += entry->length;
            }
        }
    }

    const struct limine_framebuffer_response *fb = framebuffer_request.response;
    if (fb != 0 && fb->framebuffer_count > 0 && fb->framebuffers[0] != 0) {
        const struct limine_framebuffer *f = fb->framebuffers[0];
        info->framebuffer_available = 1;
        info->framebuffer_address = f->address;
        info->framebuffer_width = f->width;
        info->framebuffer_height = f->height;
        info->framebuffer_pitch = f->pitch;
        info->framebuffer_bpp = f->bpp;
        info->red_mask_size = f->red_mask_size;
        info->red_mask_shift = f->red_mask_shift;
        info->green_mask_size = f->green_mask_size;
        info->green_mask_shift = f->green_mask_shift;
        info->blue_mask_size = f->blue_mask_size;
        info->blue_mask_shift = f->blue_mask_shift;
    }

    return 0;
}

void boot_info_dump_memmap(void) {
    const struct limine_memmap_response *memmap = memmap_request.response;
    if (memmap == 0) {
        printf("[memmap] unavailable\n");
        return;
    }
    for (uint64_t i = 0; i < memmap->entry_count; i++) {
        const struct limine_memmap_entry *entry = memmap->entries[i];
        if (entry == 0) {
            continue;
        }
        printf("[memmap] base=%x length=%x type=%u\n",
               (unsigned long long)entry->base,
               (unsigned long long)entry->length,
               (unsigned)entry->type);
    }
}
