/*
 * ndrOS x86-64 interactive shell.
 *
 * Input comes from the PS/2 keyboard and COM1. The command surface matches
 * the legacy 32-bit shell, with the 64-bit diagnostics added.
 */

#include <stdint.h>

#include "boot_info.h"
#include "fb.h"
#include "filesystem.h"
#include "keyboard.h"
#include "kernel.h"
#include "pit.h"
#include "serial.h"
#include "shell.h"

#define LINE_MAX 128

typedef struct {
    const char *name;
    const char *description;
    void (*handler)(const char *args, const boot_info_t *info);
} command_t;

static int string_compare(const char *left, const char *right) {
    while (*left != '\0' && *left == *right) {
        left++;
        right++;
    }
    return (unsigned char)*left - (unsigned char)*right;
}

static void cmd_help(const char *args, const boot_info_t *info);

static void cmd_clear(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    fb_clear();
}

static void cmd_echo(const char *args, const boot_info_t *info) {
    (void)info;
    printf("%s\n", args);
}

static void cmd_ls(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    static file_entry_t entries[16];

    printf("Directory: /\n");
    int count = fs_list_dir("/", entries, 16);
    if (count < 0) {
        printf("Unable to list the root directory.\n\n");
        return;
    }
    if (count == 0) {
        printf("(empty in-memory root; no disk filesystem is mounted)\n\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("  %s\n", entries[i].name);
    }
    printf("\n");
}

static void cmd_mkdir(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("mkdir is not implemented; no directory was created.\n");
}

static void cmd_cd(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("cd is not implemented; the current directory remains /.\n");
}

static void cmd_pwd(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("/\n");
}

static void cmd_cat(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("cat is not implemented; no file was read.\n");
}

static void cmd_sys(const char *args, const boot_info_t *info) {
    (void)args;
    printf("\n=== System Information ===\n");
    printf("OS: ndrOS\n");
    printf("Kernel: %s\n", NDROS_VERSION);
    printf("Architecture: x86 64-bit\n");
    printf("Bootloader: %s %s\n", info->bootloader_name, info->bootloader_version);
    printf("Usable RAM reported by bootloader: %u MiB\n",
           (unsigned)(info->usable_bytes / (1024 * 1024)));
    printf("Uptime: %u seconds\n", (unsigned)pit_seconds());
    printf("Filesystem: empty in-memory root; no disk mounted\n");
    printf("==========================\n\n");
}

static void cmd_mem(const char *args, const boot_info_t *info) {
    (void)args;
    printf("Memory map entries: %u\n", (unsigned)info->memmap_entry_count);
    printf("Usable: %u MiB   Total described: %u MiB\n",
           (unsigned)(info->usable_bytes / (1024 * 1024)),
           (unsigned)(info->total_bytes / (1024 * 1024)));
    printf("HHDM offset: %p\n", (void *)info->hhdm_offset);
    printf("Uptime: %u seconds\n", (unsigned)pit_seconds());
}

static void cmd_mmap(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    boot_info_dump_memmap();
}

static void cmd_fb(const char *args, const boot_info_t *info) {
    (void)args;
    if (info->framebuffer_available) {
        printf("Framebuffer: %u x %u, %u bpp, pitch %u\n",
               (unsigned)info->framebuffer_width,
               (unsigned)info->framebuffer_height,
               (unsigned)info->framebuffer_bpp,
               (unsigned)info->framebuffer_pitch);
    } else {
        printf("Framebuffer: unavailable (serial console only)\n");
    }
}

static void cmd_crash(const char *args, const boot_info_t *info) {
    (void)info;

    if (string_compare(args, "div0") == 0) {
        __asm__ volatile(
            "xor %%edx, %%edx\n\t"
            "xor %%ecx, %%ecx\n\t"
            "mov $1, %%eax\n\t"
            "div %%ecx"
            : : : "eax", "ecx", "edx");
    } else if (string_compare(args, "breakpoint") == 0) {
        __asm__ volatile("int $3");
    } else if (string_compare(args, "opcode") == 0) {
        __asm__ volatile("ud2");
    } else if (string_compare(args, "gp") == 0) {
        /* A selector far outside the GDT raises #GP with an error code. */
        __asm__ volatile("mov $0xFFFF, %%ax\n\tmov %%ax, %%ds" : : : "eax");
    } else {
        printf("Usage: crash <div0|breakpoint|opcode|gp>\n");
        return;
    }

    printf("crash: exception returned unexpectedly; system is still running.\n");
}

static void cmd_gui(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("GUI is not implemented yet; the framebuffer text console is active.\n");
}

static void cmd_shutdown(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("shutdown is not implemented; the system is still running.\n");
}

static void cmd_halt(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    printf("Halting.\n");
    for (;;) {
        __asm__ volatile("cli; hlt");
    }
}

static void cmd_panic(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;
    panic("panic test requested from the shell");
}

static const command_t commands[] = {
    {"help",     "Show available commands",                          cmd_help},
    {"clear",    "Clear the screen",                                 cmd_clear},
    {"echo",     "Print text",                                       cmd_echo},
    {"ls",       "List current directory",                           cmd_ls},
    {"mkdir",    "Not implemented (no writable filesystem)",        cmd_mkdir},
    {"cd",       "Not implemented (root only)",                      cmd_cd},
    {"pwd",      "Print working directory",                          cmd_pwd},
    {"cat",      "Not implemented (no files)",                       cmd_cat},
    {"sys",      "Show system information",                          cmd_sys},
    {"mem",      "Show memory information",                          cmd_mem},
    {"mmap",     "Dump the bootloader memory map",                   cmd_mmap},
    {"fb",       "Show framebuffer information",                     cmd_fb},
    {"crash",    "Trigger a test exception (div0, breakpoint, opcode, gp)", cmd_crash},
    {"gui",      "Not implemented (text console only)",              cmd_gui},
    {"shutdown", "Not implemented",                                  cmd_shutdown},
    {"halt",     "Halt the CPU",                                     cmd_halt},
    {"panic",    "Trigger a kernel panic",                           cmd_panic},
    {0, 0, 0}
};

static void cmd_help(const char *args, const boot_info_t *info) {
    (void)args;
    (void)info;

    printf("\nAvailable commands:\n");
    printf("==================\n");
    for (int i = 0; commands[i].name != 0; i++) {
        printf("  %s - %s\n", commands[i].name, commands[i].description);
    }
    printf("\n");
}

static void run_command(char *line, const boot_info_t *info) {
    char *command = line;
    char *args;

    while (*command == ' ' || *command == '\t') {
        command++;
    }
    if (*command == '\0') {
        return;
    }

    args = command;
    while (*args != '\0' && *args != ' ' && *args != '\t') {
        args++;
    }
    if (*args != '\0') {
        *args++ = '\0';
        while (*args == ' ' || *args == '\t') {
            args++;
        }
    }

    for (int i = 0; commands[i].name != 0; i++) {
        if (string_compare(command, commands[i].name) == 0) {
            commands[i].handler(args, info);
            return;
        }
    }
    printf("Command not found: %s\n", command);
}

/* Polled input from the keyboard controller or COM1. */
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

void shell_run(const boot_info_t *info) {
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
