/*
 * ndrOS GUI Manager
 * Window management and graphics rendering
 */

#include "gui.h"

#define MAX_WINDOWS 256
#define MAX_WIDGETS 1024
#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768

/* Colors */
#define COLOR_BLACK 0x000000
#define COLOR_WHITE 0xFFFFFF
#define COLOR_BLUE 0x0000FF
#define COLOR_GREEN 0x00FF00
#define COLOR_RED 0xFF0000
#define COLOR_GRAY 0x808080
#define COLOR_LIGHT_GRAY 0xC0C0C0

/* Forward declarations */
typedef struct window window_t;
typedef struct widget widget_t;

/* Window structure */
struct window {
    uint32_t id;
    char title[256];
    int x, y;
    int width, height;
    uint32_t bg_color;
    uint32_t fg_color;
    void (*on_paint)(window_t *);
    void (*on_click)(window_t *, int, int);
    int visible;
    int focused;
};

/* Widget structure */
struct widget {
    uint32_t id;
    uint32_t type;
    int x, y;
    int width, height;
    char label[256];
    void (*on_click)(widget_t *);
    int enabled;
};

/* Global state */
static window_t windows[MAX_WINDOWS];
static widget_t widgets[MAX_WIDGETS];
static uint32_t window_count = 0;
static uint32_t widget_count = 0;
static uint32_t focused_window = 0;
static uint32_t framebuffer_addr = 0xE0000000;

/* Initialization */
void window_manager_init(void) {
    int i;
    
    /* Initialize window array */
    for (i = 0; i < MAX_WINDOWS; i++) {
        windows[i].id = 0;
        windows[i].visible = 0;
    }
    
    /* Initialize widget array */
    for (i = 0; i < MAX_WIDGETS; i++) {
        widgets[i].id = 0;
    }
    
    /* Set up framebuffer */
    setup_framebuffer();
    
    /* Create desktop */
    create_desktop();
}

void setup_framebuffer(void) {
    /* Initialize graphics mode - TODO: implement VBE driver */
    framebuffer_addr = 0xE0000000;
}

void create_desktop(void) {
    /* Create desktop window */
    window_t *desktop = &windows[0];
    desktop->id = 1;
    strcpy(desktop->title, "Desktop");
    desktop->x = 0;
    desktop->y = 0;
    desktop->width = SCREEN_WIDTH;
    desktop->height = SCREEN_HEIGHT;
    desktop->bg_color = 0x0062B8;  /* Windows blue */
    desktop->visible = 1;
    desktop->focused = 1;
    
    window_count = 1;
    
    /* Draw wallpaper */
    draw_desktop();
}

void draw_desktop(void) {
    /* Fill entire screen with color */
    uint32_t *fb = (uint32_t *)framebuffer_addr;
    uint32_t color = 0x0062B8;
    
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        fb[i] = color;
    }
}

void theme_load_default(void) {
    /* Load default theme colors and styles */
}

/* Window operations */
uint32_t window_create(const char *title, int x, int y, int width, int height) {
    if (window_count >= MAX_WINDOWS) {
        return 0;
    }
    
    window_t *win = &windows[window_count];
    win->id = window_count;
    strcpy(win->title, title);
    win->x = x;
    win->y = y;
    win->width = width;
    win->height = height;
    win->bg_color = COLOR_LIGHT_GRAY;
    win->fg_color = COLOR_BLACK;
    win->visible = 1;
    win->focused = 0;
    
    window_count++;
    return win->id;
}

void window_draw(uint32_t win_id) {
    if (win_id >= window_count) return;
    
    window_t *win = &windows[win_id];
    
    /* Draw window frame */
    draw_rectangle(win->x, win->y, win->width, win->height, COLOR_LIGHT_GRAY);
    
    /* Draw title bar */
    draw_filled_rectangle(win->x, win->y, win->width, 25, 0x0062B8);
    
    /* Draw title text */
    draw_string(win->x + 4, win->y + 5, win->title, COLOR_WHITE);
    
    /* Draw window contents */
    if (win->on_paint) {
        win->on_paint(win);
    }
}

void window_show(uint32_t win_id) {
    if (win_id < window_count) {
        windows[win_id].visible = 1;
        window_draw(win_id);
    }
}

void window_hide(uint32_t win_id) {
    if (win_id < window_count) {
        windows[win_id].visible = 0;
    }
}

void window_close(uint32_t win_id) {
    if (win_id < window_count && win_id > 0) {  /* Don't close desktop */
        windows[win_id].visible = 0;
        windows[win_id].id = 0;
    }
}

/* Drawing primitives */
void draw_pixel(int x, int y, uint32_t color) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
    
    uint32_t *fb = (uint32_t *)framebuffer_addr;
    fb[y * SCREEN_WIDTH + x] = color;
}

void draw_rectangle(int x, int y, int width, int height, uint32_t color) {
    /* Draw rectangle outline */
    int i;
    
    /* Top and bottom edges */
    for (i = 0; i < width; i++) {
        draw_pixel(x + i, y, color);
        draw_pixel(x + i, y + height - 1, color);
    }
    
    /* Left and right edges */
    for (i = 0; i < height; i++) {
        draw_pixel(x, y + i, color);
        draw_pixel(x + width - 1, y + i, color);
    }
}

void draw_filled_rectangle(int x, int y, int width, int height, uint32_t color) {
    int i, j;
    
    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            draw_pixel(x + i, y + j, color);
        }
    }
}

void draw_string(int x, int y, const char *str, uint32_t color) {
    /* TODO: Implement font rendering */
}

/* Widget operations */
uint32_t widget_create(uint32_t type, int x, int y, int width, int height, const char *label) {
    if (widget_count >= MAX_WIDGETS) {
        return 0;
    }
    
    widget_t *widget = &widgets[widget_count];
    widget->id = widget_count;
    widget->type = type;
    widget->x = x;
    widget->y = y;
    widget->width = width;
    widget->height = height;
    strcpy(widget->label, label);
    widget->enabled = 1;
    
    widget_count++;
    return widget->id;
}

void widget_draw(uint32_t widget_id) {
    if (widget_id >= widget_count) return;
    
    widget_t *widget = &widgets[widget_id];
    
    switch (widget->type) {
        case WIDGET_BUTTON:
            draw_filled_rectangle(widget->x, widget->y, widget->width, widget->height, COLOR_LIGHT_GRAY);
            draw_rectangle(widget->x, widget->y, widget->width, widget->height, COLOR_GRAY);
            draw_string(widget->x + 5, widget->y + 5, widget->label, COLOR_BLACK);
            break;
            
        case WIDGET_LABEL:
            draw_string(widget->x, widget->y, widget->label, COLOR_BLACK);
            break;
            
        case WIDGET_TEXTBOX:
            draw_filled_rectangle(widget->x, widget->y, widget->width, widget->height, COLOR_WHITE);
            draw_rectangle(widget->x, widget->y, widget->width, widget->height, COLOR_GRAY);
            break;
    }
}

/* String utilities */
int strlen(const char *str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

void strcpy(char *dest, const char *src) {
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}
