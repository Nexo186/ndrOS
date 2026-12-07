/*
 * ndrOS System Shell
 * Command interpreter and user interface
 */

#include "shell.h"
#include "../fs/filesystem.h"

#define MAX_COMMAND_LENGTH 256

char keyboard_getchar(void);

/* Command structure */
typedef struct {
    const char *name;
    const char *description;
    int (*handler)(const char *args);
} command_t;

/* Shell state */
static char command_buffer[MAX_COMMAND_LENGTH];

/* Command handlers */
static int cmd_help(const char *args);
static int cmd_clear(const char *args);
static int cmd_echo(const char *args);
static int cmd_ls(const char *args);
static int cmd_mkdir(const char *args);
static int cmd_cd(const char *args);
static int cmd_pwd(const char *args);
static int cmd_cat(const char *args);
static int cmd_sys(const char *args);
static int cmd_crash(const char *args);
static int cmd_shutdown(const char *args);
static int cmd_gui(const char *args);

/* Command table */
static command_t commands[] = {
    {"help", "Show available commands", cmd_help},
    {"clear", "Clear screen", cmd_clear},
    {"echo", "Print text", cmd_echo},
    {"ls", "List current directory", cmd_ls},
    {"mkdir", "Not implemented (no mounted filesystem)", cmd_mkdir},
    {"cd", "Not implemented (root only)", cmd_cd},
    {"pwd", "Print working directory", cmd_pwd},
    {"cat", "Not implemented (no mounted filesystem)", cmd_cat},
    {"sys", "Show system information", cmd_sys},
    {"crash", "Trigger a test exception (div0, breakpoint, opcode, gp)", cmd_crash},
    {"gui", "Not implemented (no framebuffer)", cmd_gui},
    {"shutdown", "Not implemented", cmd_shutdown},
    {NULL, NULL, NULL}
};

/* Shell startup */
void shell_start(void) {
    printf("========================================\n");
    printf("  ndrOS Shell v%s\n", NDROS_VERSION);
    printf("  Type 'help' for available commands\n");
    printf("========================================\n\n");
    
    shell_spawn();
}

void shell_spawn(void) {
    int running = 1;
    
    while (running) {
        printf("ndros> ");
        
        /* Read command line */
        if (read_line(command_buffer, MAX_COMMAND_LENGTH) < 0) {
            printf("Input too long; command discarded.\n");
            continue;
        }
        
        /* Parse and execute command */
        running = execute_command(command_buffer);
    }
}

/* Command line parsing */
int read_line(char *buffer, int max_length) {
    int i = 0;
    int overflow = 0;

    if (buffer == NULL || max_length <= 0) {
        return -1;
    }
    
    while (1) {
        char c = read_char();
        
        if (c == '\n') {
            buffer[i] = '\0';
            printf("\n");
            return overflow ? -1 : i;
        } else if (c == '\b' && i > 0) {
            if (!overflow) {
                i--;
                printf("\b \b");
            }
        } else if (c == '\t') {
            if (i < max_length - 1 && !overflow) {
                buffer[i++] = ' ';
                printf(" ");
            } else {
                overflow = 1;
            }
        } else if (c >= ' ' && c < 127) {
            if (i < max_length - 1 && !overflow) {
                buffer[i++] = c;
                printf("%c", c);
            } else {
                /* Consume through Enter so the tail is not a second command. */
                overflow = 1;
            }
        }
    }
}

static int is_shell_space(char c) {
    return c == ' ' || c == '\t';
}

int parse_command(const char *input, char *cmd, size_t cmd_size,
                  char *args, size_t args_size) {
    size_t i = 0;
    size_t j = 0;

    if (input == NULL || cmd == NULL || args == NULL ||
        cmd_size == 0 || args_size == 0) {
        return -1;
    }

    cmd[0] = '\0';
    args[0] = '\0';
    
    /* Skip leading whitespace */
    while (is_shell_space(input[i])) i++;
    
    /* Extract command */
    while (input[i] && !is_shell_space(input[i])) {
        if (j >= cmd_size - 1) {
            cmd[0] = '\0';
            return -1;
        }
        cmd[j++] = input[i++];
    }
    cmd[j] = '\0';
    
    /* Skip whitespace between the command and its arguments. */
    while (is_shell_space(input[i])) i++;
    
    /* Copy arguments without overrunning the caller's buffer. */
    j = 0;
    while (input[i]) {
        if (j >= args_size - 1) {
            args[0] = '\0';
            return -1;
        }
        args[j++] = input[i++];
    }
    args[j] = '\0';
    
    return 0;
}

int execute_command(const char *input) {
    char cmd[MAX_COMMAND_LENGTH];
    char args[MAX_COMMAND_LENGTH];
    int i = 0;
    
    if (parse_command(input, cmd, sizeof(cmd), args, sizeof(args)) != 0) {
        printf("Command or arguments too long; command discarded.\n");
        return 1;
    }
    
    if (strlen(cmd) == 0) {
        return 1;
    }
    
    /* Search command table */
    while (commands[i].name != NULL) {
        if (strcmp(cmd, commands[i].name) == 0) {
            return commands[i].handler(args);
        }
        i++;
    }
    
    printf("Command not found: %s\n", cmd);
    return 1;
}

/* Built-in commands */
static int cmd_help(const char *args) {
    int i = 0;
    
    printf("\nAvailable commands:\n");
    printf("==================\n");
    
    while (commands[i].name != NULL) {
        printf("  %s - %s\n", commands[i].name, commands[i].description);
        i++;
    }
    
    printf("\n");
    return 1;
}

static int cmd_clear(const char *args) {
    (void)args;
    video_clear();
    return 1;
}

static int cmd_echo(const char *args) {
    printf("%s\n", args);
    return 1;
}

static int cmd_ls(const char *args) {
    (void)args;
    printf("Directory: /\n");
    file_entry_t entries[32];
    int count = fs_list_dir("/", entries, 32);
    if (count == 0) {
        printf("(empty in-memory root; no disk filesystem is mounted)\n\n");
        return 1;
    }
    for (int i = 0; i < count; i++) {
        printf("  %s\n", entries[i].name);
    }
    printf("\n");
    return 1;
}

static int cmd_mkdir(const char *args) {
    (void)args;
    printf("mkdir is not implemented; no directory was created.\n");
    return 1;
}

static int cmd_cd(const char *args) {
    (void)args;
    printf("cd is not implemented; the current directory remains /.\n");
    return 1;
}

static int cmd_pwd(const char *args) {
    printf("/\n");
    return 1;
}

static int cmd_cat(const char *args) {
    (void)args;
    printf("cat is not implemented; no file was read.\n");
    return 1;
}

static int cmd_sys(const char *args) {
    (void)args;
    printf("\n=== System Information ===\n");
    printf("OS: ndrOS\n");
    printf("Kernel: %s\n", NDROS_VERSION);
    printf("Architecture: x86 32-bit\n");
    if (memory_get_total_mib() != 0) {
        printf("Usable RAM reported by bootloader: %d MiB\n", memory_get_total_mib());
    } else {
        printf("Usable RAM: unavailable (Multiboot memory info missing)\n");
    }
    printf("Uptime: %d seconds\n", timer_get_seconds());
    printf("Filesystem: empty in-memory root; no disk mounted\n");
    printf("==========================\n\n");
    return 1;
}

static int cmd_gui(const char *args) {
    (void)args;
    printf("\nGUI is unavailable: framebuffer setup is not implemented yet.\n");
    printf("The command-line shell is still active.\n\n");
    return 1;
}

/*
 * Deliberately trigger a CPU exception to exercise the diagnostic path.
 * This is opt-in: it stops the machine and is meant for VM testing.
 */
static int cmd_crash(const char *args) {
    if (strcmp(args, "div0") == 0) {
        /* Inline asm so the compiler cannot optimize the division away. */
        asm volatile(
            "xor %%edx, %%edx\n\t"
            "xor %%ecx, %%ecx\n\t"
            "mov $1, %%eax\n\t"
            "div %%ecx"
            : : : "eax", "ecx", "edx");
    } else if (strcmp(args, "breakpoint") == 0) {
        asm volatile("int $3");
    } else if (strcmp(args, "opcode") == 0) {
        asm volatile("ud2");
    } else if (strcmp(args, "gp") == 0) {
        /* Selector 0x18 is outside the kernel GDT: #GP with error code 0x18. */
        asm volatile("mov $0x18, %%ax\n\tmov %%ax, %%ds" : : : "eax");
    } else {
        printf("Usage: crash <div0|breakpoint|opcode|gp>\n");
        return 1;
    }

    printf("crash: exception returned unexpectedly; system is still running.\n");
    return 1;
}

static int cmd_shutdown(const char *args) {
    (void)args;
    printf("shutdown is not implemented; the system is still running.\n");
    return 1;
}

/* Utility functions */
int strlen(const char *str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

char read_char(void) {
    return keyboard_getchar();
}
