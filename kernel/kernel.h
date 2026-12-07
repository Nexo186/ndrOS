/*
 * ndrOS Kernel Header
 * Core kernel definitions and prototypes
 */

#ifndef KERNEL_H
#define KERNEL_H

/* Define basic types without C library dependency */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef int int32_t;
typedef unsigned int size_t;
typedef int ssize_t;

#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1

/* Architecture-specific definitions */
#define ARCH_X86_32 1
#define NDROS_VERSION "0.1.1"

/* Memory definitions */
#define KERNEL_BASE 0x100000
#define KERNEL_SIZE 0x100000
#define USER_SPACE_BASE 0x400000

/* Device I/O macros */
#define outb(port, val) \
    asm volatile("out %0, %1" : : "a"((uint8_t)(val)), "d"((uint16_t)(port)))
#define inb(port) \
    ({ uint8_t _v; asm volatile("in %1, %0" : "=a"(_v) : "d"((uint16_t)(port))); _v; })
#define outw(port, val) \
    asm volatile("out %0, %1" : : "a"((uint16_t)(val)), "d"((uint16_t)(port)))
#define inw(port) \
    ({ uint16_t _v; asm volatile("in %1, %0" : "=a"(_v) : "d"((uint16_t)(port))); _v; })

/* Process states */
#define PROC_READY    1
#define PROC_RUNNING  2
#define PROC_WAITING  3
#define PROC_BLOCKED  4
#define PROC_DEAD     5

/* Video subsystem */
void video_init(void);
void video_clear(void);
void video_mode_set(int cols, int rows);
void video_putchar(char c);
void video_newline(void);
void video_write_string(const char *str);

/* Interrupt handling */
void interrupts_init(void);
void idt_initialize(void);
void pic_initialize(void);

/* Timer */
void timer_init(void);
void pit_initialize(uint32_t frequency);
void timer_interrupt_handler(void);
uint32_t timer_get_seconds(void);

/* Keyboard */
void keyboard_init(void);
void keyboard_controller_init(void);

/* Serial diagnostics (COM1) */
void serial_init(void);
void serial_putchar(char c);
void console_putchar(char c);

/* File system */
void fs_init(void);
void filesystem_mount_root(void);

/* GUI */
void gui_init(void);
void window_manager_init(void);
void theme_load_default(void);

/* Shell */
void shell_start(void);
void shell_spawn(void);

/* Memory management */
void memory_init(uint32_t boot_magic, uint32_t boot_info_address);
uint32_t memory_get_total_mib(void);
void *kmalloc(size_t size);
void kfree(void *ptr);

/* Process management */
uint32_t process_create(const char *name, void *entry_point);
void process_yield(void);

/* Utility functions */
void printf(const char *format, ...);
void panic(const char *message);
void pic_send_eoi(uint8_t irq);
void print_string(const char *str);
void print_number(int num);
void print_hex(int num);

#endif /* KERNEL_H */
