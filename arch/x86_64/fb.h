/*
 * ndrOS x86-64 framebuffer text console.
 */

#ifndef NDROS_X86_64_FB_H
#define NDROS_X86_64_FB_H

#include "boot_info.h"

void fb_init(const boot_info_t *info);
int fb_available(void);
void fb_putchar(char c);
void fb_clear(void);

#endif /* NDROS_X86_64_FB_H */
