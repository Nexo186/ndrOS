/*
 * ndrOS x86-64 entry point (Limine protocol).
 *
 * Limine loads this ELF in 64-bit long mode with paging enabled and jumps to
 * the ELF entry point. Interrupts are disabled and no stack is guaranteed, so
 * set up our own stack before calling C.
 */

.code64

.section .text
.global _start
.type _start, @function
_start:
    cli
    lea stack_top(%rip), %rsp
    xor %rbp, %rbp
    call kmain
1:  hlt
    jmp 1b
.size _start, . - _start

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

.section .note.GNU-stack,"",@progbits
