/*
 * ndrOS VBE Driver Header
 * Graphics and video mode definitions
 */

#ifndef VBE_DRIVER_H
#define VBE_DRIVER_H

#include "../kernel/kernel.h"

/* VBE mode constants */
#define VBE_MODE_640x480x8      0x0101
#define VBE_MODE_800x600x8      0x0103
#define VBE_MODE_1024x768x8     0x0105
#define VBE_MODE_1024x768x32    0x0118
#define VBE_MODE_1280x1024x32   0x011B

/* VBE initialization */
int vbe_init(void);

/* Mode management */
int vbe_set_mode(uint16_t mode);

/* Framebuffer operations */
uint32_t vbe_get_framebuffer(void);
void vbe_fill_screen(uint32_t color);
void vbe_put_pixel(uint16_t x, uint16_t y, uint32_t color);
void vbe_draw_hline(uint16_t x, uint16_t y, uint16_t length, uint32_t color);
void vbe_draw_vline(uint16_t x, uint16_t y, uint16_t length, uint32_t color);
void vbe_draw_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
void vbe_fill_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

#endif /* VBE_DRIVER_H */
