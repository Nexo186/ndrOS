/*
 * ndrOS x86-64 IDT and interrupt dispatch.
 */

#ifndef NDROS_X86_64_INTERRUPTS_H
#define NDROS_X86_64_INTERRUPTS_H

#include <stdint.h>

/* Frame layout produced by interrupt_stubs.S. */
typedef struct {
    uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    uint64_t rbp, rdi, rsi, rdx, rcx, rbx, rax;
    uint64_t vector;
    uint64_t error_code;
    uint64_t rip;
    uint64_t cs;
    uint64_t rflags;
    uint64_t rsp;
    uint64_t ss;
} interrupt_frame_t;

void idt_init(void);
void interrupts_enable(void);

#endif /* NDROS_X86_64_INTERRUPTS_H */
