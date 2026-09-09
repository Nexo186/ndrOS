/*
 * ndrOS GUI Header
 * GUI subsystem definitions
 */

#ifndef GUI_H
#define GUI_H

#include "../kernel/kernel.h"

/* Widget types */
#define WIDGET_BUTTON   1
#define WIDGET_LABEL    2
#define WIDGET_TEXTBOX  3
#define WIDGET_CHECKBOX 4
#define WIDGET_COMBOBOX 5
#define WIDGET_LISTBOX  6

/* Window operations */
uint32_t window_create(const char *title, int x, int y, int width, int height);
void window_draw(uint32_t win_id);
void window_show(uint32_t win_id);
void window_hide(uint32_t win_id);
void window_close(uint32_t win_id);

/* GUI initialization */
void window_manager_init(void);
void setup_framebuffer(void);
void create_desktop(void);
void draw_desktop(void);
void theme_load_default(void);

/* Drawing primitives */
void draw_pixel(int x, int y, uint32_t color);
void draw_rectangle(int x, int y, int width, int height, uint32_t color);
void draw_filled_rectangle(int x, int y, int width, int height, uint32_t color);
void draw_string(int x, int y, const char *str, uint32_t color);

/* Widget operations */
uint32_t widget_create(uint32_t type, int x, int y, int width, int height, const char *label);
void widget_draw(uint32_t widget_id);

/* Utility functions */
int strlen(const char *str);
void strcpy(char *dest, const char *src);

#endif /* GUI_H */
