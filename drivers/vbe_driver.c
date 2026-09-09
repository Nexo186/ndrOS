/*
 * ndrOS VESA BIOS Extensions (VBE) Driver
 * Graphics mode initialization and framebuffer management
 */

#include "vbe_driver.h"

/* VBE controller information */
typedef struct {
    char signature[4];           /* "VBE2" */
    uint16_t version;
    uint32_t oem_string_ptr;
    uint8_t capabilities;
    uint32_t video_mode_ptr;
    uint16_t total_memory;
    uint16_t oem_software_version;
    uint32_t vendor_name_ptr;
    uint32_t product_name_ptr;
    uint32_t product_revision_ptr;
    uint8_t reserved[222];
    uint8_t oem_data[256];
} __attribute__((packed)) vbe_controller_info_t;

/* VBE mode information */
typedef struct {
    uint16_t attributes;
    uint8_t window_a_attributes;
    uint8_t window_b_attributes;
    uint16_t window_granularity;
    uint16_t window_size;
    uint16_t window_a_start;
    uint16_t window_b_start;
    uint32_t window_function_ptr;
    uint16_t bytes_per_scanline;
    uint16_t x_resolution;
    uint16_t y_resolution;
    uint8_t x_char_size;
    uint8_t y_char_size;
    uint8_t number_of_planes;
    uint8_t bits_per_pixel;
    uint8_t number_of_banks;
    uint8_t memory_model;
    uint8_t bank_size;
    uint8_t number_of_image_pages;
    uint8_t reserved1;
    uint8_t red_mask_size;
    uint8_t red_field_position;
    uint8_t green_mask_size;
    uint8_t green_field_position;
    uint8_t blue_mask_size;
    uint8_t blue_field_position;
    uint8_t reserved_mask_size;
    uint8_t reserved_field_position;
    uint8_t direct_color_attributes;
    uint32_t linear_frame_buffer;
    uint32_t off_screen_mem_offset;
    uint16_t off_screen_mem_size;
    uint8_t reserved2[206];
} __attribute__((packed)) vbe_mode_info_t;

/* Global VBE state */
static vbe_controller_info_t controller_info;
static vbe_mode_info_t mode_info;
static uint32_t framebuffer_base = 0;

/* Forward declarations */
int vbe_get_controller_info(vbe_controller_info_t *info);
int vbe_get_mode_info(uint16_t mode, vbe_mode_info_t *info);

/* Initialize VBE */
int vbe_init(void) {
    /* Get VBE controller information */
    int ret = vbe_get_controller_info(&controller_info);
    if (ret != 0) {
        return -1;
    }
    
    return 0;
}

/* Get VBE controller information */
int vbe_get_controller_info(vbe_controller_info_t *info) {
    /* Use BIOS interrupt 0x10 to get VBE info */
    /* This is typically done during bootloader phase */
    
    /* Placeholder implementation */
    info->version = 0x0300;  /* VBE 3.0 */
    info->capabilities = 0x01;
    info->total_memory = 256;  /* 256 * 64KB = 16 MB */
    
    return 0;
}

/* Get VBE mode information */
int vbe_get_mode_info(uint16_t mode, vbe_mode_info_t *info) {
    /* Use BIOS interrupt 0x10 to get mode info */
    
    /* Placeholder implementation for 1024x768x32 */
    info->x_resolution = 1024;
    info->y_resolution = 768;
    info->bits_per_pixel = 32;
    info->bytes_per_scanline = 4096;
    info->linear_frame_buffer = 0xE0000000;
    
    return 0;
}

/* Set graphics mode */
int vbe_set_mode(uint16_t mode) {
    /* Use BIOS interrupt 0x10 to set video mode */
    
    int ret = vbe_get_mode_info(mode, &mode_info);
    if (ret != 0) {
        return -1;
    }
    
    framebuffer_base = mode_info.linear_frame_buffer;
    
    return 0;
}

/* Get current mode information */
vbe_mode_info_t *vbe_get_current_mode_info(void) {
    return &mode_info;
}

/* Get framebuffer base address */
uint32_t vbe_get_framebuffer(void) {
    return framebuffer_base;
}

/* Fill screen with color */
void vbe_fill_screen(uint32_t color) {
    uint32_t *fb = (uint32_t *)framebuffer_base;
    uint32_t size = mode_info.x_resolution * mode_info.y_resolution;
    
    for (uint32_t i = 0; i < size; i++) {
        fb[i] = color;
    }
}

/* Put pixel on screen */
void vbe_put_pixel(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= mode_info.x_resolution || y >= mode_info.y_resolution) {
        return;
    }
    
    uint32_t *fb = (uint32_t *)framebuffer_base;
    fb[y * mode_info.x_resolution + x] = color;
}

/* Draw horizontal line */
void vbe_draw_hline(uint16_t x, uint16_t y, uint16_t length, uint32_t color) {
    uint32_t *fb = (uint32_t *)framebuffer_base;
    
    for (uint16_t i = 0; i < length; i++) {
        if (x + i < mode_info.x_resolution) {
            fb[y * mode_info.x_resolution + x + i] = color;
        }
    }
}

/* Draw vertical line */
void vbe_draw_vline(uint16_t x, uint16_t y, uint16_t length, uint32_t color) {
    uint32_t *fb = (uint32_t *)framebuffer_base;
    
    for (uint16_t i = 0; i < length; i++) {
        if (y + i < mode_info.y_resolution) {
            fb[(y + i) * mode_info.x_resolution + x] = color;
        }
    }
}

/* Draw rectangle */
void vbe_draw_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    vbe_draw_hline(x, y, width, color);
    vbe_draw_hline(x, y + height - 1, width, color);
    vbe_draw_vline(x, y, height, color);
    vbe_draw_vline(x + width - 1, y, height, color);
}

/* Fill rectangle */
void vbe_fill_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (uint16_t i = 0; i < height; i++) {
        vbe_draw_hline(x, y + i, width, color);
    }
}
