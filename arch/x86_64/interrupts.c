/*
 * ndrOS x86-64 IDT, exception diagnostics, and IRQ dispatch.
 */

#include <stdint.h>

#include "interrupts.h"
#include "kernel.h"
#include "keyboard.h"
#include "pit.h"

#define IDT_SIZE 256
#define KERNEL_CODE_SELECTOR 0x28
#define IDT_GATE_INTERRUPT 0x8E

typedef struct {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
} __attribute__((packed)) idt_entry_t;

typedef struct {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) idt_descriptor_t;

static idt_entry_t idt[IDT_SIZE];

#define EXCEPTION_LIST \
    X(0)  X(1)  X(2)  X(3)  X(4)  X(5)  X(6)  X(7) \
    X(8)  X(9)  X(10) X(11) X(12) X(13) X(14) X(15) \
    X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) \
    X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31)

#define IRQ_LIST \
    X(0)  X(1)  X(2)  X(3)  X(4)  X(5)  X(6)  X(7) \
    X(8)  X(9)  X(10) X(11) X(12) X(13) X(14) X(15)

#define X(n) extern void isr##n(void);
EXCEPTION_LIST
#undef X
#define X(n) extern void irq##n(void);
IRQ_LIST
#undef X
extern void isr_default(void);

typedef void (*stub_t)(void);

static const stub_t exception_stubs[32] = {
#define X(n) isr##n,
    EXCEPTION_LIST
#undef X
};

static const stub_t irq_stubs[16] = {
#define X(n) irq##n,
    IRQ_LIST
#undef X
};

static const char *const exception_names[32] = {
    "Divide error", "Debug", "Non-maskable interrupt", "Breakpoint",
    "Overflow", "BOUND range exceeded", "Invalid opcode",
    "Device not available", "Double fault", "Coprocessor segment overrun",
    "Invalid TSS", "Segment not present", "Stack-segment fault",
    "General protection fault", "Page fault", "Reserved (15)",
    "x87 floating-point error", "Alignment check", "Machine check",
    "SIMD floating-point error", "Virtualization exception",
    "Control protection exception", "Reserved (22)", "Reserved (23)",
    "Reserved (24)", "Reserved (25)", "Reserved (26)", "Reserved (27)",
    "Reserved (28)", "VMM communication exception", "Security exception",
    "Reserved (31)"
};

static void set_gate(uint8_t index, uint64_t handler, uint8_t ist) {
    idt[index].offset_low = (uint16_t)(handler & 0xFFFF);
    idt[index].selector = KERNEL_CODE_SELECTOR;
    idt[index].ist = ist & 0x7;
    idt[index].type_attr = IDT_GATE_INTERRUPT;
    idt[index].offset_mid = (uint16_t)((handler >> 16) & 0xFFFF);
    idt[index].offset_high = (uint32_t)((handler >> 32) & 0xFFFFFFFF);
    idt[index].zero = 0;
}

void idt_init(void) {
    for (int i = 0; i < IDT_SIZE; i++) {
        set_gate((uint8_t)i, (uint64_t)isr_default, 0);
    }
    for (int i = 0; i < 32; i++) {
        set_gate((uint8_t)i, (uint64_t)exception_stubs[i], 0);
    }
    for (int i = 0; i < 16; i++) {
        set_gate((uint8_t)(32 + i), (uint64_t)irq_stubs[i], 0);
    }

    idt_descriptor_t descriptor;
    descriptor.limit = sizeof(idt) - 1;
    descriptor.base = (uint64_t)&idt;
    __asm__ volatile("lidt %0" : : "m"(descriptor));
}

void interrupts_enable(void) {
    __asm__ volatile("sti");
}

/*
 * Fatal CPU exception. The frame carries the exact faulting context; print it
 * and halt. Returning would just re-run the faulting instruction.
 */
void exception_handler(interrupt_frame_t *frame) {
    static volatile int already_handling = 0;

    __asm__ volatile("cli");

    if (already_handling) {
        for (;;) {
            __asm__ volatile("hlt");
        }
    }
    already_handling = 1;

    printf("\n!!! CPU EXCEPTION !!!\n");
    if (frame->vector < 32) {
        printf("  %s (vector %d)\n", exception_names[frame->vector],
               (int)frame->vector);
    } else {
        printf("  Unexpected interrupt (vector %d)\n", (int)frame->vector);
    }
    printf("  Error code: %x\n", (unsigned long long)frame->error_code);
    printf("  RIP: %x  CS: %x  RFLAGS: %x\n",
           (unsigned long long)frame->rip, (unsigned long long)frame->cs,
           (unsigned long long)frame->rflags);

    if (frame->vector == 14) {
        uint64_t cr2;
        __asm__ volatile("mov %%cr2, %0" : "=r"(cr2));
        printf("  Page fault address (CR2): %x\n", (unsigned long long)cr2);
    }

    printf("  Registers: RAX %x  RBX %x  RCX %x  RDX %x\n",
           (unsigned long long)frame->rax, (unsigned long long)frame->rbx,
           (unsigned long long)frame->rcx, (unsigned long long)frame->rdx);
    printf("             RSI %x  RDI %x  RBP %x  RSP %x\n",
           (unsigned long long)frame->rsi, (unsigned long long)frame->rdi,
           (unsigned long long)frame->rbp, (unsigned long long)frame->rsp);

    printf("\nSystem halted. Reset or power off the machine.\n");
    for (;;) {
        __asm__ volatile("hlt");
    }
}

void irq_handler(interrupt_frame_t *frame) {
    uint64_t irq = frame->vector - 32;

    switch (irq) {
        case 0:
            pit_tick();
            break;
        case 1:
            keyboard_irq();
            break;
        default:
            /* Masked by the PIC; nothing to do if it ever fires. */
            break;
    }
}
