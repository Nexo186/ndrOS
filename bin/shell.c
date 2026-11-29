/*
 * ndrOS System Shell
 * Command interpreter and user interface
 */

#include "shell.h"
#include "../fs/filesystem.h"

#define MAX_COMMAND_LENGTH 256
#define MAX_HISTORY 100

char keyboard_getchar(void);

/* Command structure */
typedef struct {
    const char *name;
    const char *description;
    int (*handler)(const char *args);
} command_t;

/* Shell state */
static char command_buffer[MAX_COMMAND_LENGTH];
static char **command_history[MAX_HISTORY];
static int history_index = 0;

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
        read_line(command_buffer, MAX_COMMAND_LENGTH);
        
        /* Parse and execute command */
        running = execute_command(command_buffer);
    }
}

/* Command line parsing */
int read_line(char *buffer, int max_length) {
    int i = 0;
    
    while (i < max_length - 1) {
        char c = read_char();
        
        if (c == '\n') {
            buffer[i] = '\0';
            printf("\n");
            return i;
        } else if (c == '\b' && i > 0) {
            i--;
            printf("\b \b");
        } else if (c >= ' ' && c < 127) {
            buffer[i++] = c;
            printf("%c", c);
        }
    }
    
    buffer[i] = '\0';
    return i;
}

int parse_command(const char *input, char *cmd, char *args) {
    int i = 0;
    
    /* Skip leading whitespace */
    while (input[i] == ' ') i++;
    
    /* Extract command */
    int j = 0;
    while (input[i] && input[i] != ' ') {
        cmd[j++] = input[i++];
    }
    cmd[j] = '\0';
    
    /* Skip whitespace */
    while (input[i] == ' ') i++;
    
    /* Extract arguments */
    j = 0;
    while (input[i]) {
        args[j++] = input[i++];
    }
    args[j] = '\0';
    
    return 0;
}

int execute_command(const char *input) {
    char cmd[256];
    char args[256];
    int i = 0;
    
    parse_command(input, cmd, args);
    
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
