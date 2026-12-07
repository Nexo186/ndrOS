/*
 * ndrOS x86-64 kernel: shared declarations.
 */

#ifndef NDROS_X86_64_KERNEL_H
#define NDROS_X86_64_KERNEL_H

#include <stdint.h>

#define NDROS_VERSION "0.2.0-a1"

/* Console output: serial plus framebuffer when available. */
void console_putc(char c);

/* Minimal formatted output (%c %s %d %u %x %p %%). */
void printf(const char *format, ...);

/* Fatal error: report the reason and halt the machine. */
__attribute__((noreturn)) void panic(const char *reason);

#endif /* NDROS_X86_64_KERNEL_H */
