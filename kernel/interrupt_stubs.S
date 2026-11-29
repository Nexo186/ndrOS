.code32
.extern handle_divide_by_zero
.extern handle_single_step
.extern handle_breakpoint
.extern handle_overflow
.extern handle_invalid_instruction
.extern handle_general_protection
.extern handle_page_fault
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

.macro EXCEPTION name, handler, has_error=0
.global \name
\name:
    cli
.if !\has_error
    push $0
.endif
    pushal
    push %esp
    call \handler
    add $4, %esp
    popal
    add $4, %esp
    iret
.endm

EXCEPTION exception_divide_by_zero, handle_divide_by_zero
EXCEPTION exception_single_step, handle_single_step
EXCEPTION exception_breakpoint, handle_breakpoint
EXCEPTION exception_overflow, handle_overflow
EXCEPTION exception_invalid_instruction, handle_invalid_instruction
EXCEPTION exception_general_protection, handle_general_protection, 1
EXCEPTION exception_page_fault, handle_page_fault, 1

.global exception_halt
exception_halt:
    cli
1:  hlt
    jmp 1b

.macro IRQ name, handler, number
.global \name
\name:
    pushal
    push %esp
    call \handler
    add $4, %esp
    popal
    push $\number
    call pic_send_eoi
    add $4, %esp
    iret
.endm
.extern pic_send_eoi

IRQ irq_timer, handle_irq_timer, 0
IRQ irq_keyboard, handle_irq_keyboard, 1
IRQ irq_cascade, handle_irq_cascade, 2
IRQ irq_serial1, handle_irq_serial1, 3
IRQ irq_serial2, handle_irq_serial2, 4
IRQ irq_parallel, handle_irq_parallel, 5
IRQ irq_floppy, handle_irq_floppy, 6
IRQ irq_parallel2, handle_irq_parallel2, 7
IRQ irq_rtc, handle_irq_rtc, 8
IRQ irq_acpi, handle_irq_acpi, 9
IRQ irq_nic1, handle_irq_nic1, 10
IRQ irq_nic2, handle_irq_nic2, 11
IRQ irq_ps2_mouse, handle_irq_ps2_mouse, 12
IRQ irq_fpu, handle_irq_fpu, 13
IRQ irq_ata1, handle_irq_ata1, 14
IRQ irq_ata2, handle_irq_ata2, 15
