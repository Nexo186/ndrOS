/*
 * ndrOS x86-64 interrupt entry stubs.
 *
 * In long mode the CPU always pushes SS, RSP, RFLAGS, CS and RIP, plus an
 * error code for some exceptions. These stubs normalize the frame by always
 * pushing a vector number and an error code (a dummy zero when the CPU did
 * not supply one), then save the general-purpose registers.
 *
 * Stack layout handed to exception_handler()/irq_handler() (low to high):
 *   r15 r14 r13 r12 r11 r10 r9 r8 rbp rdi rsi rdx rcx rbx rax
 *   vector error_code rip cs rflags rsp ss
 * This must stay in sync with interrupt_frame_t in interrupts.h.
 */

.code64

.extern exception_handler
.extern irq_handler
.extern pic_send_eoi

.macro ISR_NOERR number
.global isr\number
isr\number:
    pushq $0
    pushq $\number
    jmp isr_common
.endm

.macro ISR_ERR number
.global isr\number
isr\number:
    pushq $\number
    jmp isr_common
.endm

ISR_NOERR 0    /* Divide error */
ISR_NOERR 1    /* Debug */
ISR_NOERR 2    /* NMI */
ISR_NOERR 3    /* Breakpoint */
ISR_NOERR 4    /* Overflow */
ISR_NOERR 5    /* BOUND range exceeded */
ISR_NOERR 6    /* Invalid opcode */
ISR_NOERR 7    /* Device not available */
ISR_ERR   8    /* Double fault */
ISR_NOERR 9    /* Coprocessor segment overrun */
ISR_ERR   10   /* Invalid TSS */
ISR_ERR   11   /* Segment not present */
ISR_ERR   12   /* Stack-segment fault */
ISR_ERR   13   /* General protection fault */
ISR_ERR   14   /* Page fault */
ISR_NOERR 15   /* Reserved */
ISR_NOERR 16   /* x87 floating-point error */
ISR_ERR   17   /* Alignment check */
ISR_NOERR 18   /* Machine check */
ISR_NOERR 19   /* SIMD floating-point error */
ISR_NOERR 20   /* Virtualization exception */
ISR_ERR   21   /* Control protection exception */
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_ERR   29   /* VMM communication exception */
ISR_ERR   30   /* Security exception */
ISR_NOERR 31   /* Reserved */

/* Save the full register set so both exception dumps and IRQ returns are
 * correct. The push order is the reverse of the struct field order. */
.macro SAVE_REGS
    push %rax
    push %rbx
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %rbp
    push %r8
    push %r9
    push %r10
    push %r11
    push %r12
    push %r13
    push %r14
    push %r15
.endm

.macro RESTORE_REGS
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %r11
    pop %r10
    pop %r9
    pop %r8
    pop %rbp
    pop %rdi
    pop %rsi
    pop %rdx
    pop %rcx
    pop %rbx
    pop %rax
.endm

isr_common:
    SAVE_REGS
    mov %rsp, %rdi          /* interrupt_frame_t *frame */
    call exception_handler
    /* exception_handler is fatal; stop if it ever returns. */
1:  hlt
    jmp 1b

.macro IRQ number
.global irq\number
irq\number:
    pushq $0
    pushq $\number
    SAVE_REGS
    mov %rsp, %rdi
    call irq_handler
    /* EOI before restoring registers: pic_send_eoi clobbers caller-saved
     * registers, and the interrupted context must see none of that. */
    mov $\number, %edi
    call pic_send_eoi
    RESTORE_REGS
    add $16, %rsp          /* vector + error code */
    iretq
.endm

IRQ 0
IRQ 1
IRQ 2
IRQ 3
IRQ 4
IRQ 5
IRQ 6
IRQ 7
IRQ 8
IRQ 9
IRQ 10
IRQ 11
IRQ 12
IRQ 13
IRQ 14
IRQ 15

/* Catch-all for unused IDT vectors. */
.global isr_default
isr_default:
    pushq $0
    pushq $-1
    jmp isr_common

.section .note.GNU-stack,"",@progbits
