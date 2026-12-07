/*
 * ndrOS x86-64 kernel entry and early initialization.
 *
 * A1 milestone: boot through Limine, bring up serial and framebuffer output,
 * copy boot metadata into kernel-owned structures, install an IDT and the
 * legacy PIC/PIT, and run an interactive shell fed by PS/2 keyboard IRQs and
 * polled serial input. Paging management and user mode are later milestones.
 */

#include <stdint.h>

#include "boot_info.h"
#include "fb.h"
#include "interrupts.h"
#include "keyboard.h"
#include "kernel.h"
#include "pic.h"
#include "pit.h"
#include "serial.h"

#define LINE_MAX 128

static void print_string(const char *text) {
    while (*text != '\0') {
        console_putc(*text++);
    }
}

static void print_uint(uint64_t value, unsigned base, unsigned min_digits) {
    char buffer[32];
    unsigned count = 0;

    do {
        unsigned digit = (unsigned)(value % base);
        buffer[count++] = (char)(digit < 10 ? '0' + digit : 'a' + digit - 10);
        value /= base;
    } while (value != 0);

    while (count < min_digits) {
        buffer[count++] = '0';
    }
    while (count > 0) {
        console_putc(buffer[--count]);
    }
}

void console_putc(char c) {
    serial_putc(c);
    fb_putchar(c);
}

void printf(const char *format, ...) {
    __builtin_va_list args;
    __builtin_va_start(args, format);

    for (; *format != '\0'; format++) {
        if (*format != '%') {
            console_putc(*format);
            continue;
        }

        format++;
        switch (*format) {
            case 'c':
                console_putc((char)__builtin_va_arg(args, int));
                break;
            case 's': {
                const char *text = __builtin_va_arg(args, const char *);
                print_string(text != 0 ? text : "(null)");
                break;
            }
            case 'd': {
                int value = __builtin_va_arg(args, int);
                if (value < 0) {
                    console_putc('-');
                    print_uint((uint64_t)(-(int64_t)value), 10, 0);
                } else {
                    print_uint((uint64_t)value, 10, 0);
                }
                break;
            }
            case 'u':
                print_uint((uint64_t)__builtin_va_arg(args, unsigned int), 10, 0);
                break;
            case 'x':
                print_uint(__builtin_va_arg(args, unsigned long long), 16, 0);
                break;
            case 'p':
                console_putc('0');
                console_putc('x');
                print_uint((uint64_t)__builtin_va_arg(args, void *), 16, 16);
                break;
            case '%':
                console_putc('%');
                break;
            default:
                console_putc('%');
                if (*format != '\0') {
                    console_putc(*format);
                } else {
                    return;
                }
                break;
        }
    }

    __builtin_va_end(args);
}

__attribute__((noreturn)) void panic(const char *reason) {
    __asm__ volatile("cli");

    printf("\n!!! KERNEL PANIC !!!\n");
    printf("%s\n", reason);
    printf("System halted.\n");

    for (;;) {
        __asm__ volatile("hlt");
    }
}

static void run_command(const char *line, const boot_info_t *info) {
    if (line[0] == '\0') {
        return;
    }
    if (line[0] == 'h' && line[1] == 'e' && line[2] == 'l' && line[3] == 'p' && line[4] == '\0') {
        printf("Commands: help, mem, mmap, fb, panic, halt\n");
    } else if (line[0] == 'm' && line[1] == 'e' && line[2] == 'm' && line[3] == '\0') {
        printf("Memory map entries: %u\n", (unsigned)info->memmap_entry_count);
        printf("Usable: %u MiB   Total described: %u MiB\n",
               (unsigned)(info->usable_bytes / (1024 * 1024)),
               (unsigned)(info->total_bytes / (1024 * 1024)));
        printf("HHDM offset: %p\n", (void *)info->hhdm_offset);
        printf("Uptime: %u seconds\n", (unsigned)pit_seconds());
    } else if (line[0] == 'm' && line[1] == 'm' && line[2] == 'a' && line[3] == 'p' && line[4] == '\0') {
        boot_info_dump_memmap();
    } else if (line[0] == 'f' && line[1] == 'b' && line[2] == '\0') {
        if (info->framebuffer_available) {
            printf("Framebuffer: %u x %u, %u bpp, pitch %u\n",
                   (unsigned)info->framebuffer_width,
                   (unsigned)info->framebuffer_height,
                   (unsigned)info->framebuffer_bpp,
                   (unsigned)info->framebuffer_pitch);
        } else {
            printf("Framebuffer: unavailable (serial console only)\n");
        }
    } else if (line[0] == 'p' && line[1] == 'a' && line[2] == 'n' &&
               line[3] == 'i' && line[4] == 'c' && line[5] == '\0') {
        panic("panic test requested from the shell");
    } else if (line[0] == 'h' && line[1] == 'a' && line[2] == 'l' && line[3] == 't') {
        printf("Halting.\n");
        for (;;) {
            __asm__ volatile("cli; hlt");
        }
    } else {
        printf("Unknown command: %s (try help)\n", line);
    }
}

/* Polled input from the keyboard controller or COM1. The keyboard IRQ path
 * is installed but the platform may route PIC interrupts through an unmapped
 * APIC page, so polling keeps input working until paging is available. */
static int input_getc(char *out) {
    keyboard_poll();
    if (keyboard_pop(out)) {
        return 1;
    }
    if (serial_has_input()) {
        *out = serial_getc();
        return 1;
    }
    return 0;
}

/*
 * Interactive shell. Interrupts are enabled; the idle wait spins with
 * `pause` because timer IRQs may not be delivered until the APIC page is
 * mapped by the future paging code.
 */
static void shell_run(const boot_info_t *info) {
    char line[LINE_MAX];
    unsigned length = 0;

    printf("ndros64> ");

    for (;;) {
        char c;

        if (!input_getc(&c)) {
            __asm__ volatile("pause");
            continue;
        }

        if (c == '\r' || c == '\n') {
            printf("\n");
            line[length] = '\0';
            run_command(line, info);
            length = 0;
            printf("ndros64> ");
        } else if (c == '\b' || c == 0x7F) {
            if (length > 0) {
                length--;
                printf("\b \b");
            }
        } else if (c >= 32 && c < 127) {
            if (length + 1 < LINE_MAX) {
                line[length++] = c;
                printf("%c", c);
            }
        }
    }
}

void kmain(void) {
    serial_init();
    serial_putc('\n');

    boot_info_t info;
    if (boot_info_init(&info) != 0) {
        panic("unsupported Limine base revision");
    }

#ifdef NDROS_TEST_NO_FRAMEBUFFER
    /* Build-time test hook: exercise the serial-only fallback path. */
    info.framebuffer_available = 0;
#endif

    fb_init(&info);

    printf("ndrOS 64-bit kernel v%s\n", NDROS_VERSION);
    printf("Built %s %s\n", __DATE__, __TIME__);
    printf("Bootloader: %s %s\n", info.bootloader_name, info.bootloader_version);
    printf("Usable memory: %u MiB (%u bytes)\n",
           (unsigned)(info.usable_bytes / (1024 * 1024)),
           (unsigned)info.usable_bytes);

    if (info.framebuffer_available) {
        printf("Framebuffer: %u x %u x %u bpp\n",
               (unsigned)info.framebuffer_width,
               (unsigned)info.framebuffer_height,
               (unsigned)info.framebuffer_bpp);
    } else {
        printf("Framebuffer unavailable; serial console only.\n");
    }

    printf("ndrOS64 ready.\n\n");

    idt_init();
    pic_init();
    pit_init(100);
    keyboard_init();
    interrupts_enable();

    shell_run(&info);
}
