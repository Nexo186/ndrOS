/*
 * ndrOS low-level interrupt entry stubs.
 *
 * The CPU pushes an iret frame on every interrupt: eflags, cs, eip and, for
 * some exceptions, an error code. These stubs normalize that frame by always
 * pushing a vector number and an error code (a dummy zero when the CPU did not
 * supply one), then save the general-purpose registers with pushal.
 *
 * Stack layout handed to exception_handler() (low to high address):
 *   edi esi ebp esp | ebx edx ecx eax | vector error_code | eip cs eflags
 * This must stay in sync with interrupt_frame_t in interrupts.c.
 */

.code32

.extern exception_handler
.extern handle_irq_timer
.extern handle_irq_keyboard
.extern handle_irq_cascade
.extern handle_irq_serial1
.extern handle_irq_serial2
.extern handle_irq_parallel
.extern handle_irq_floppy
.extern handle_irq_parallel2
.extern handle_irq_rtc
.extern handle_irq_acpi
.extern handle_irq_nic1
.extern handle_irq_nic2
.extern handle_irq_ps2_mouse
.extern handle_irq_fpu
.extern handle_irq_ata1
.extern handle_irq_ata2
.extern pic_send_eoi

/* Exception where the CPU does not push an error code. */
.macro EXCEPTION_NOERR number
.global exception\number
exception\number:
    cli
    push $0
    push $\number
    jmp exception_common
.endm

/* Exception where the CPU pushes an error code before eip. */
.macro EXCEPTION_ERR number
.global exception\number
exception\number:
    cli
    push $\number
    jmp exception_common
.endm

EXCEPTION_NOERR 0   /* Divide error */
EXCEPTION_NOERR 1   /* Debug */
EXCEPTION_NOERR 2   /* NMI */
EXCEPTION_NOERR 3   /* Breakpoint */
EXCEPTION_NOERR 4   /* Overflow */
EXCEPTION_NOERR 5   /* BOUND range exceeded */
EXCEPTION_NOERR 6   /* Invalid opcode */
EXCEPTION_NOERR 7   /* Device not available */
EXCEPTION_ERR   8   /* Double fault */
EXCEPTION_NOERR 9   /* Coprocessor segment overrun */
EXCEPTION_ERR   10  /* Invalid TSS */
EXCEPTION_ERR   11  /* Segment not present */
EXCEPTION_ERR   12  /* Stack-segment fault */
EXCEPTION_ERR   13  /* General protection fault */
EXCEPTION_ERR   14  /* Page fault */
EXCEPTION_NOERR 15  /* Reserved */
EXCEPTION_NOERR 16  /* x87 floating-point error */
EXCEPTION_ERR   17  /* Alignment check */
EXCEPTION_NOERR 18  /* Machine check */
EXCEPTION_NOERR 19  /* SIMD floating-point error */
EXCEPTION_NOERR 20  /* Virtualization exception */
EXCEPTION_ERR   21  /* Control protection exception */
EXCEPTION_NOERR 22
EXCEPTION_NOERR 23
EXCEPTION_NOERR 24
EXCEPTION_NOERR 25
EXCEPTION_NOERR 26
EXCEPTION_NOERR 27
EXCEPTION_NOERR 28
EXCEPTION_ERR   29  /* VMM communication exception */
EXCEPTION_ERR   30  /* Security exception */
EXCEPTION_NOERR 31  /* Reserved */

exception_common:
    pushal
    push %esp
    call exception_handler
    add $4, %esp
    popal
    add $8, %esp
    iret

/* Catch-all for IDT vectors with no dedicated handler. */
.global default_interrupt
default_interrupt:
    cli
    push $0
    push $0xFFFFFFFF
    jmp exception_common

/*
 * Hardware IRQ stubs. Interrupt gates clear IF on entry, so the handler runs
 * with interrupts disabled and iret restores the caller's flags.
 * pic_send_eoi() ignores spurious IRQs instead of acknowledging them.
 *
 * EOI must be sent before popal: pic_send_eoi() is C code and clobbers
 * caller-saved registers. Restoring the interrupted context afterwards keeps
 * those clobbers from leaking into the code the IRQ interrupted.
 */
.macro IRQ number, handler
.global irq\number
irq\number:
    pushal
    call \handler
    push $\number
    call pic_send_eoi
    add $4, %esp
    popal
    iret
.endm

IRQ 0,  handle_irq_timer
IRQ 1,  handle_irq_keyboard
IRQ 2,  handle_irq_cascade
IRQ 3,  handle_irq_serial1
IRQ 4,  handle_irq_serial2
IRQ 5,  handle_irq_parallel
IRQ 6,  handle_irq_floppy
IRQ 7,  handle_irq_parallel2
IRQ 8,  handle_irq_rtc
IRQ 9,  handle_irq_acpi
IRQ 10, handle_irq_nic1
IRQ 11, handle_irq_nic2
IRQ 12, handle_irq_ps2_mouse
IRQ 13, handle_irq_fpu
IRQ 14, handle_irq_ata1
IRQ 15, handle_irq_ata2

.section .note.GNU-stack,"",@progbits
