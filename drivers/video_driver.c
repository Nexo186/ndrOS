/* 
 * ndrOS Video Driver
 * Text mode and graphics mode support
 */

#include "../kernel/kernel.h"

/* VGA text mode constants */
#define VGA_TEXT_WIDTH 80
#define VGA_TEXT_HEIGHT 25
#define VGA_TEXT_BASE 0xB8000

/* Cursor position */
static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;

/* Video memory pointer */
static uint16_t *video_memory = (uint16_t *)VGA_TEXT_BASE;

/* Forward declarations */
static void update_cursor(void);

/* Color constants */
#define BLACK 0
#define BLUE 1
#define GREEN 2
#define CYAN 3
#define RED 4
#define MAGENTA 5
#define BROWN 6
#define LIGHT_GRAY 7
#define DARK_GRAY 8
#define LIGHT_BLUE 9
#define LIGHT_GREEN 10
#define LIGHT_CYAN 11
#define LIGHT_RED 12
#define LIGHT_MAGENTA 13
#define YELLOW 14
#define WHITE 15

/* Initialize video */
void video_init(void) {
    cursor_x = 0;
    cursor_y = 0;
    video_clear();
}

/* Clear screen */
void video_clear(void) {
    uint16_t blank = (WHITE << 8) | ' ';
    
    for (int i = 0; i < VGA_TEXT_WIDTH * VGA_TEXT_HEIGHT; i++) {
        video_memory[i] = blank;
    }
    
    cursor_x = 0;
    cursor_y = 0;
}

/* Write character to screen */
void video_putchar(char c) {
    uint16_t attr = (WHITE << 8) | (BLACK << 12);
    
    if (c == '\n') {
        cursor_y++;
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x += 4;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            video_memory[cursor_y * VGA_TEXT_WIDTH + cursor_x] = (attr | ' ');
        }
    } else {
        video_memory[cursor_y * VGA_TEXT_WIDTH + cursor_x] = (attr | c);
        cursor_x++;
    }
    
    /* Newline if at end of row */
    if (cursor_x >= VGA_TEXT_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    
    /* Scroll if at bottom */
    if (cursor_y >= VGA_TEXT_HEIGHT) {
        uint16_t blank = attr | ' ';
        
        for (int i = 0; i < VGA_TEXT_WIDTH * (VGA_TEXT_HEIGHT - 1); i++) {
            video_memory[i] = video_memory[i + VGA_TEXT_WIDTH];
        }
        
        for (int i = 0; i < VGA_TEXT_WIDTH; i++) {
            video_memory[(VGA_TEXT_HEIGHT - 1) * VGA_TEXT_WIDTH + i] = blank;
        }
        
        cursor_y = VGA_TEXT_HEIGHT - 1;
    }
    
    update_cursor();
}

/* Write string */
void print_string(const char *str) {
    while (*str) {
        console_putchar(*str++);
    }
}

/* Print number */
void print_number(int num) {
    if (num < 0) {
        console_putchar('-');
        num = -num;
    }
    
    if (num >= 10) {
        print_number(num / 10);
    }
    
    console_putchar('0' + (num % 10));
}

/* Print hex number */
void print_hex(int num) {
    const char *hex = "0123456789ABCDEF";
    
    console_putchar('0');
    console_putchar('x');
    
    for (int i = 7; i >= 0; i--) {
        console_putchar(hex[(num >> (i * 4)) & 0xF]);
    }
}

/* Move to newline */
void video_newline(void) {
    video_putchar('\n');
}

/* Update cursor position */
static void update_cursor(void) {
    uint16_t pos = cursor_y * VGA_TEXT_WIDTH + cursor_x;
    
    /* Set cursor position via VGA ports */
    outb(0x3D4, 14);
    outb(0x3D5, pos >> 8);
    outb(0x3D4, 15);
    outb(0x3D5, pos);
}

/* Set video mode */
void video_mode_set(int cols, int rows) {
    /* TODO: Implement mode setting */
}
