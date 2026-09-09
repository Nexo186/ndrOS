; ndrOS Bootloader (Stage 2)
; Transition to protected mode and load kernel

BITS 16
ORG 0x10000

stage2_start:
    mov ax, 0x1000
    mov ds, ax
    mov es, ax

    ; Display progress
    mov si, stage2_msg
    call print_string

    ; Enable A20 line
    call enable_a20

    ; Load GDT
    lgdt [gdt_descriptor]

    ; Enter protected mode
    mov eax, cr0
    or eax, 0x01
    mov cr0, eax

    ; Flush prefetch queue
    jmp 0x08:protected_mode

BITS 32
protected_mode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000

    ; Load kernel from disk
    call load_kernel

    ; Jump to kernel
    jmp 0x08:0x100000

BITS 16
enable_a20:
    mov ax, 0x2401
    int 0x15
    ret

print_string:
    lodsb
    cmp al, 0
    je .done
    mov ah, 0x0E
    int 0x10
    jmp print_string
.done:
    ret

load_kernel:
    ret

; Global Descriptor Table
gdt:
    dd 0, 0
    db 0xFF, 0xFF, 0, 0, 0, 10011010b, 11001111b, 0
    db 0xFF, 0xFF, 0, 0, 0, 10010010b, 11001111b, 0

gdt_descriptor:
    dw 24
    dd gdt

stage2_msg: db "Stage 2 loaded", 0
