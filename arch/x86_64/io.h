/*
 * ndrOS x86-64 port I/O helpers.
 */

#ifndef NDROS_X86_64_IO_H
#define NDROS_X86_64_IO_H

#include <stdint.h>

static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile("out %0, %1" : : "a"(value), "d"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile("in %1, %0" : "=a"(value) : "d"(port));
    return value;
}

#endif /* NDROS_X86_64_IO_H */
