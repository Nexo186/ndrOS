; ndrOS Bootloader (Stage 1)
; Real-mode x86 bootloader for ndrOS

BITS 16
ORG 0x7C00

; Boot signature
boot_start:
    jmp short main
    nop

; BIOS Parameter Block (BPB) for FAT12
OEM_label:      db "NDROS   "
bytes_per_sec:  dw 512
sec_per_cluster: db 1
reserved_secs:  dw 1
fats:            db 2
root_entries:   dw 224
total_sectors:  dw 2880
media:           db 0xF0
sec_per_fat:    dw 9
sec_per_track:  dw 18
heads:           dw 2
hidden_secs:    dd 0
total_sec_big:  dd 0
drive_num:      db 0
reserved:       db 0
boot_sig:       db 0x29
serial_num:     dd 0x12345678
volume_label:   db "NDROS BOOT "
fs_type:        db "FAT12   "

main:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    ; Clear screen
    mov ax, 0x0003
    int 0x10

    ; Display boot message
    mov si, boot_msg
    call print_string

    ; Load stage 2 bootloader from disk
    mov ax, 0x1000
    mov es, ax
    xor bx, bx
    mov ah, 0x02
    mov al, 0x01
    mov ch, 0x00
    mov cl, 0x02
    mov dh, 0x00
    mov dl, 0x80
    int 0x13

    jc disk_error

    ; Jump to stage 2
    jmp 0x1000:0x0000

disk_error:
    mov si, error_msg
    call print_string
    jmp halt

print_string:
    lodsb
    cmp al, 0
    je .done
    mov ah, 0x0E
    int 0x10
    jmp print_string
.done:
    ret

halt:
    hlt
    jmp halt

boot_msg:   db "ndrOS Bootloader v1.0", 0x0D, 0x0A, "Loading kernel...", 0x0D, 0x0A, 0
error_msg:  db "ERROR: Disk read failed!", 0x0D, 0x0A, 0

; Boot signature
times 510 - ($ - $$) db 0
dw 0xAA55
