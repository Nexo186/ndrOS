/*
 * ndrOS Kernel
 * Main kernel implementation
 */

#include "kernel.h"

/* Kernel version information */
#define NDROS_BUILD_DATE __DATE__
#define MULTIBOOT_BOOT_MAGIC 0x2BADB002u
#define MULTIBOOT_INFO_MEMORY 0x00000001u

/* Memory management structures */
typedef struct {
    uint32_t flags;
    uint32_t mem_used;
    uint32_t mem_total;
    uint32_t mem_free;
} memory_info_t;

/* Process control block */
typedef struct {
    uint32_t pid;
    uint32_t priority;
    uint32_t state;
    void *stack;
    void *entry_point;
} process_t;

/* Global kernel state */
static memory_info_t kernel_memory;
static process_t process_table[256];
static uint32_t process_count = 0;

typedef struct {
    uint32_t flags;
    uint32_t mem_lower_kb;
    uint32_t mem_upper_kb;
} multiboot_memory_info_t;

void print_banner(void);

/* Kernel entry point */
void kmain(uint32_t boot_magic, uint32_t boot_info_address) {
    /* Bring up text output first so later device failures remain visible. */
    video_init();
    serial_init();
    video_clear();
    printf("ndrOS is starting...\n");

    /* Initialize memory management */
    memory_init(boot_magic, boot_info_address);
    
    /* Initialize interrupt handling */
    interrupts_init();
    
    /* Initialize timer */
    timer_init();
    
    /* Initialize keyboard */
    keyboard_init();
    
    /* Display boot banner */
    print_banner();
    
    /* Initialize file system */
    fs_init();
    
    /* Keep startup in VGA text mode until a real framebuffer is supplied. */
    /* Enable hardware IRQs after IDT, PIC, PIT, and device setup. */
    asm volatile("sti");

    /* Recognizable boot-success marker for console/serial log checks. */
    printf("ndrOS ready.\n\n");

    /* Start shell */
    shell_start();

    /* Enter idle loop */
    for (;;) {
        asm volatile("hlt");
    }
}

/* Kernel initialization routines */
void memory_init(uint32_t boot_magic, uint32_t boot_info_address) {
    kernel_memory.mem_total = 0;
    kernel_memory.mem_used = 0;
    kernel_memory.mem_free = 0;
    kernel_memory.flags = 0;

    if (boot_magic == MULTIBOOT_BOOT_MAGIC && boot_info_address != 0) {
        const multiboot_memory_info_t *info =
            (const multiboot_memory_info_t *)boot_info_address;
        if (info->flags & MULTIBOOT_INFO_MEMORY) {
            uint32_t usable_kb = info->mem_lower_kb + info->mem_upper_kb;
            kernel_memory.mem_total = usable_kb * 1024u;
            kernel_memory.mem_used = 0x100000u; /* Reserve the first MiB. */
            if (kernel_memory.mem_total > kernel_memory.mem_used) {
                kernel_memory.mem_free = kernel_memory.mem_total - kernel_memory.mem_used;
            }
            kernel_memory.flags = 1;
        }
    }
}

uint32_t memory_get_total_mib(void) {
    return kernel_memory.mem_total / (1024u * 1024u);
}

void interrupts_init(void) {
    /* Initialize IDT and set up interrupt handlers */
    idt_initialize();
    pic_initialize();
}

void timer_init(void) {
    /* Initialize PIT (Programmable Interval Timer) */
    pit_initialize(100);  /* 100 Hz is enough for shell input and basic timing */
}

void keyboard_init(void) {
    /* Initialize keyboard controller */
    keyboard_controller_init();
}

void fs_init(void) {
    /* Initialize file system */
    filesystem_mount_root();
}

void gui_init(void) {
    /* Initialize GUI subsystem */
    window_manager_init();
    theme_load_default();
}

void print_banner(void) {
    printf("================================\n");
    printf("  ndrOS Kernel v%s\n", NDROS_VERSION);
    printf("  Built: %s\n", NDROS_BUILD_DATE);
    if (kernel_memory.flags & 1) {
        printf("  Usable RAM reported by bootloader: %d MiB\n", memory_get_total_mib());
    } else {
        printf("  Usable RAM: unavailable (boot info missing)\n");
    }
    printf("================================\n\n");
    
    printf("System initialization complete.\n");
    printf("Starting command-line shell...\n\n");
}

/* Process management routines */
uint32_t process_create(const char *name, void *entry_point) {
    if (process_count >= 256) {
        return 0;  /* Process table full */
    }
    
    process_t *proc = &process_table[process_count];
    proc->pid = process_count;
    proc->entry_point = entry_point;
    proc->state = 1;  /* Ready */
    proc->priority = 0;
    
    process_count++;
    return proc->pid;
}

void process_yield(void) {
    /* Yield CPU to next process */
    asm volatile("int $0x20");
}

/* Memory allocation */
void *kmalloc(size_t size) {
    if (kernel_memory.mem_free < size) {
        return NULL;
    }
    
    kernel_memory.mem_used += size;
    kernel_memory.mem_free -= size;
    
    return (void *)(0x100000 + kernel_memory.mem_used - size);
}

void kfree(void *ptr) {
    /* Simple free - in a real OS this would be more complex */
    if (ptr != NULL) {
        kernel_memory.mem_free += 4096;  /* Assume 4KB blocks */
    }
}

/* Utility functions */
void console_putchar(char c) {
    video_putchar(c);
    serial_putchar(c);
}

void printf(const char *format, ...) {
    /* Basic printf implementation */
    __builtin_va_list args;
    __builtin_va_start(args, format);
    
    while (*format) {
        if (*format == '%') {
            format++;
            switch (*format) {
                case 'd': {
                    int num = __builtin_va_arg(args, int);
                    print_number(num);
                    break;
                }
                case 's': {
                    char *str = __builtin_va_arg(args, char *);
                    print_string(str);
                    break;
                }
                case 'c': {
                    int ch = __builtin_va_arg(args, int);
                    console_putchar((char)ch);
                    break;
                }
                case 'x': {
                    int num = __builtin_va_arg(args, int);
                    print_hex(num);
                    break;
                }
            }
        } else if (*format == '\n') {
            console_putchar('\n');
        } else {
            console_putchar(*format);
        }
        format++;
    }
    
    __builtin_va_end(args);
}

void panic(const char *message) {
    printf("\n!!! KERNEL PANIC !!!\n");
    printf("%s\n", message);
    printf("System halted.\n");
    
    for (;;) {
        asm volatile("hlt");
    }
}
