/*
 * ndrOS x86-64 framebuffer text console.
 *
 * Draws an 8x16 bitmap font into a linear framebuffer supplied by the
 * bootloader. Supports 32/24/16 bpp using the channel masks reported by the
 * bootloader. If no framebuffer is available, every call is a no-op and the
 * serial console remains the only output.
 */

#include <stdint.h>

#include "fb.h"

extern const uint8_t font8x16[95][16];

#define FONT_WIDTH 8
#define FONT_HEIGHT 16

static uint8_t *framebuffer = 0;
static uint64_t fb_width = 0;
static uint64_t fb_height = 0;
static uint64_t fb_pitch = 0;
static uint16_t fb_bpp = 0;

static uint8_t red_size, red_shift;
static uint8_t green_size, green_shift;
static uint8_t blue_size, blue_shift;

static uint32_t fg_color = 0;
static uint32_t bg_color = 0;

static uint32_t columns = 0;
static uint32_t rows = 0;
static uint32_t cursor_x = 0;
static uint32_t cursor_y = 0;

static uint32_t pack_color(uint8_t r, uint8_t g, uint8_t b) {
    uint32_t color = 0;
    if (red_size != 0) {
        color |= ((uint32_t)(r >> (8 - red_size))) << red_shift;
    }
    if (green_size != 0) {
        color |= ((uint32_t)(g >> (8 - green_size))) << green_shift;
    }
    if (blue_size != 0) {
        color |= ((uint32_t)(b >> (8 - blue_size))) << blue_shift;
    }
    return color;
}

static void put_pixel(uint64_t x, uint64_t y, uint32_t color) {
    if (x >= fb_width || y >= fb_height) {
        return;
    }
    uint8_t *row = framebuffer + y * fb_pitch;
    switch (fb_bpp) {
        case 32:
            *(uint32_t *)(row + x * 4) = color;
            break;
        case 24: {
            uint8_t *pixel = row + x * 3;
            pixel[0] = (uint8_t)(color & 0xFF);
            pixel[1] = (uint8_t)((color >> 8) & 0xFF);
            pixel[2] = (uint8_t)((color >> 16) & 0xFF);
            break;
        }
        case 16:
            *(uint16_t *)(row + x * 2) = (uint16_t)color;
            break;
        default:
            /* Unsupported depth: leave the framebuffer untouched. */
            break;
    }
}

static void copy_bytes(uint8_t *dst, const uint8_t *src, uint64_t count) {
    uint64_t i = 0;
    for (; i + 8 <= count; i += 8) {
        *(uint64_t *)(dst + i) = *(const uint64_t *)(src + i);
    }
    for (; i < count; i++) {
        dst[i] = src[i];
    }
}

static void fill_row(uint64_t y, uint64_t from_x, uint64_t to_x, uint32_t color) {
    for (uint64_t x = from_x; x < to_x; x++) {
        put_pixel(x, y, color);
    }
}

void fb_init(const boot_info_t *info) {
    if (info == 0 || !info->framebuffer_available || info->framebuffer_address == 0 ||
        (info->framebuffer_bpp != 16 && info->framebuffer_bpp != 24 &&
         info->framebuffer_bpp != 32)) {
        framebuffer = 0;
        return;
    }

    framebuffer = (uint8_t *)info->framebuffer_address;
    fb_width = info->framebuffer_width;
    fb_height = info->framebuffer_height;
    fb_pitch = info->framebuffer_pitch;
    fb_bpp = info->framebuffer_bpp;

    red_size = info->red_mask_size;
    red_shift = info->red_mask_shift;
    green_size = info->green_mask_size;
    green_shift = info->green_mask_shift;
    blue_size = info->blue_mask_size;
    blue_shift = info->blue_mask_shift;

    columns = (uint32_t)(fb_width / FONT_WIDTH);
    rows = (uint32_t)(fb_height / FONT_HEIGHT);
    cursor_x = 0;
    cursor_y = 0;

    fg_color = pack_color(0xE8, 0xE8, 0xE8);
    bg_color = pack_color(0x10, 0x10, 0x10);

    for (uint64_t y = 0; y < fb_height; y++) {
        fill_row(y, 0, fb_width, bg_color);
    }
}

int fb_available(void) {
    return framebuffer != 0;
}

void fb_clear(void) {
    if (framebuffer == 0) {
        return;
    }
    for (uint64_t y = 0; y < fb_height; y++) {
        fill_row(y, 0, fb_width, bg_color);
    }
    cursor_x = 0;
    cursor_y = 0;
}

static void scroll(void) {
    if (fb_height <= FONT_HEIGHT) {
        return;
    }
    for (uint64_t y = FONT_HEIGHT; y < fb_height; y++) {
        copy_bytes(framebuffer + (y - FONT_HEIGHT) * fb_pitch,
                   framebuffer + y * fb_pitch, fb_pitch);
    }
    for (uint64_t y = fb_height - FONT_HEIGHT; y < fb_height; y++) {
        fill_row(y, 0, fb_width, bg_color);
    }
}

static void draw_glyph(uint32_t cell_x, uint32_t cell_y, char c) {
    if (c < 32 || c > 126) {
        c = '?';
    }
    const uint8_t *glyph = font8x16[(uint8_t)c - 32];
    uint64_t base_y = (uint64_t)cell_y * FONT_HEIGHT;

    for (uint32_t gy = 0; gy < FONT_HEIGHT; gy++) {
        uint8_t bits = glyph[gy];
        uint64_t py = base_y + gy;
        for (uint32_t gx = 0; gx < FONT_WIDTH; gx++) {
            uint32_t color = (bits & (0x80u >> gx)) ? fg_color : bg_color;
            put_pixel((uint64_t)cell_x * FONT_WIDTH + gx, py, color);
        }
    }
}

void fb_putchar(char c) {
    if (framebuffer == 0) {
        return;
    }

    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        for (int i = 0; i < 4; i++) {
            fb_putchar(' ');
        }
        return;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
        } else if (cursor_y > 0) {
            cursor_y--;
            cursor_x = columns - 1;
        }
        draw_glyph(cursor_x, cursor_y, ' ');
    } else {
        draw_glyph(cursor_x, cursor_y, c);
        cursor_x++;
    }

    if (cursor_x >= columns) {
        cursor_x = 0;
        cursor_y++;
    }
    while (cursor_y >= rows) {
        scroll();
        cursor_y--;
    }
}
