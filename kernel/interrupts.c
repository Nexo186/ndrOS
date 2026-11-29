/*
 * ndrOS Interrupt Descriptor Table (IDT)
 * Interrupt and exception handling
 */

#include "kernel.h"

void keyboard_interrupt_handler(void);

/* IDT Entry Structure */
typedef struct {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t type_attr;
    uint16_t offset_high;
} __attribute__((packed)) idt_entry_t;

/* Interrupt frame */
typedef struct {
    uint32_t eax, ebx, ecx, edx;
    uint32_t esi, edi, esp, ebp;
    uint32_t eip, eflags;
} interrupt_frame_t;

#define IDT_SIZE 256
#define KERNEL_CODE_SELECTOR 0x08
static idt_entry_t idt[IDT_SIZE];
void set_idt_entry(int index, uint32_t handler);

/* IDT descriptor */
typedef struct {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) idt_descriptor_t;

/* Exception handlers */
void exception_divide_by_zero(void);
void exception_single_step(void);
void exception_breakpoint(void);
void exception_overflow(void);
void exception_invalid_instruction(void);
void exception_general_protection(void);
void exception_page_fault(void);
void exception_halt(void);

/* IRQ handlers */
void irq_timer(void);
void irq_keyboard(void);
void irq_cascade(void);
void irq_serial1(void);
void irq_serial2(void);
void irq_parallel(void);
void irq_floppy(void);
void irq_parallel2(void);
void irq_rtc(void);
void irq_acpi(void);
void irq_nic1(void);
void irq_nic2(void);
void irq_ps2_mouse(void);
void irq_fpu(void);
void irq_ata1(void);
void irq_ata2(void);

/* Initialize IDT */
void idt_initialize(void) {
    int i;
    
    /* Clear IDT */
    for (i = 0; i < IDT_SIZE; i++) {
        idt[i].offset_low = 0;
        idt[i].offset_high = 0;
        idt[i].selector = KERNEL_CODE_SELECTOR;
        idt[i].zero = 0;
        idt[i].type_attr = 0x8E;  /* 32-bit interrupt gate */
    }

    /* Give otherwise unhandled CPU exceptions a safe stop handler. */
    for (i = 0; i < 32; i++) {
        set_idt_entry(i, (uint32_t)exception_halt);
    }
    
    /* Set up exception handlers */
    set_idt_entry(0, (uint32_t)exception_divide_by_zero);
    set_idt_entry(1, (uint32_t)exception_single_step);
    set_idt_entry(3, (uint32_t)exception_breakpoint);
    set_idt_entry(4, (uint32_t)exception_overflow);
    set_idt_entry(6, (uint32_t)exception_invalid_instruction);
    set_idt_entry(13, (uint32_t)exception_general_protection);
    set_idt_entry(14, (uint32_t)exception_page_fault);
    
    /* Set up IRQ handlers */
    set_idt_entry(32, (uint32_t)irq_timer);
    set_idt_entry(33, (uint32_t)irq_keyboard);
    set_idt_entry(34, (uint32_t)irq_cascade);
    set_idt_entry(35, (uint32_t)irq_serial1);
    set_idt_entry(36, (uint32_t)irq_serial2);
    set_idt_entry(37, (uint32_t)irq_parallel);
    set_idt_entry(38, (uint32_t)irq_floppy);
    set_idt_entry(39, (uint32_t)irq_parallel2);
    set_idt_entry(40, (uint32_t)irq_rtc);
    set_idt_entry(41, (uint32_t)irq_acpi);
    set_idt_entry(42, (uint32_t)irq_nic1);
    set_idt_entry(43, (uint32_t)irq_nic2);
    set_idt_entry(44, (uint32_t)irq_ps2_mouse);
    set_idt_entry(45, (uint32_t)irq_fpu);
    set_idt_entry(46, (uint32_t)irq_ata1);
    set_idt_entry(47, (uint32_t)irq_ata2);
    
    /* Load IDT */
    idt_descriptor_t desc;
    desc.limit = sizeof(idt) - 1;
    desc.base = (uint32_t)&idt;
    
    asm volatile("lidt %0" : : "m"(desc));
}

/* Set IDT entry */
void set_idt_entry(int index, uint32_t handler) {
    idt[index].offset_low = handler & 0xFFFF;
    idt[index].offset_high = (handler >> 16) & 0xFFFF;
}

/* Exception handlers - stubs that call C handlers */
void handle_divide_by_zero(interrupt_frame_t *frame) {
    printf("EXCEPTION: Division by zero\n");
}

void handle_single_step(interrupt_frame_t *frame) {
    printf("EXCEPTION: Single step\n");
}

void handle_breakpoint(interrupt_frame_t *frame) {
    printf("EXCEPTION: Breakpoint\n");
}

void handle_overflow(interrupt_frame_t *frame) {
    printf("EXCEPTION: Overflow\n");
}

void handle_invalid_instruction(interrupt_frame_t *frame) {
    printf("EXCEPTION: Invalid instruction\n");
}

void handle_general_protection(interrupt_frame_t *frame) {
    printf("EXCEPTION: General protection fault\n");
    printf("  Error code: 0x%x\n", 0);
}

void handle_page_fault(interrupt_frame_t *frame) {
    uint32_t cr2;
    asm volatile("mov %%cr2, %0" : "=r"(cr2));
    
    printf("EXCEPTION: Page fault at 0x%x\n", cr2);
}

/* IRQ handlers */
void handle_irq_timer(interrupt_frame_t *frame) {
    (void)frame;
    timer_interrupt_handler();
}

void handle_irq_keyboard(interrupt_frame_t *frame) {
    (void)frame;
    keyboard_interrupt_handler();
}

/* Other IRQ stub handlers */
void handle_irq_cascade(interrupt_frame_t *frame) { }
void handle_irq_serial1(interrupt_frame_t *frame) { }
void handle_irq_serial2(interrupt_frame_t *frame) { }
void handle_irq_parallel(interrupt_frame_t *frame) { }
void handle_irq_floppy(interrupt_frame_t *frame) { }
void handle_irq_parallel2(interrupt_frame_t *frame) { }
void handle_irq_rtc(interrupt_frame_t *frame) { }
void handle_irq_acpi(interrupt_frame_t *frame) { }
void handle_irq_nic1(interrupt_frame_t *frame) { }
void handle_irq_nic2(interrupt_frame_t *frame) { }
void handle_irq_ps2_mouse(interrupt_frame_t *frame) { }
void handle_irq_fpu(interrupt_frame_t *frame) { }
void handle_irq_ata1(interrupt_frame_t *frame) { }
void handle_irq_ata2(interrupt_frame_t *frame) { }
