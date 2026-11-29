/* Multiboot 1 entry point. GRUB enters in 32-bit protected mode. */
.set MB_MAGIC, 0x1BADB002
.set MB_FLAGS, 0x00000003
.set MB_CHECKSUM, -(MB_MAGIC + MB_FLAGS)

.section .multiboot,"a"
.align 4
.long MB_MAGIC
.long MB_FLAGS
.long MB_CHECKSUM

.section .text
.code32
.global _start
.type _start, @function
.extern kmain
_start:
    /* Preserve Multiboot v1 registers across GDT setup. */
    mov %eax, %esi
    mov %ebx, %edi
    cli
    lgdt gdt_descriptor
    ljmp $0x08, $gdt_cs_reload
gdt_cs_reload:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    mov $stack_top, %esp
    xor %ebp, %ebp
    /* Keep the i386 call stack aligned; kmain(magic, info_address). */
    sub $8, %esp
    push %edi
    push %esi
    call kmain
    add $16, %esp
1:  hlt
    jmp 1b

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

.section .rodata
.align 8
gdt_start:
    .quad 0x0000000000000000
    .quad 0x00CF9A000000FFFF
    .quad 0x00CF92000000FFFF
gdt_end:
gdt_descriptor:
    .word gdt_end - gdt_start - 1
    .long gdt_start
