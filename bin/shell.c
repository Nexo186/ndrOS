/*
 * ndrOS System Shell
 * Command interpreter and user interface
 */

#include "shell.h"

#define MAX_COMMAND_LENGTH 256
#define MAX_HISTORY 100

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
    {"ls", "List directory contents", cmd_ls},
    {"mkdir", "Create directory", cmd_mkdir},
    {"cd", "Change directory", cmd_cd},
    {"pwd", "Print working directory", cmd_pwd},
    {"cat", "Display file contents", cmd_cat},
    {"sys", "Show system information", cmd_sys},
    {"gui", "Start GUI environment", cmd_gui},
    {"shutdown", "Shutdown system", cmd_shutdown},
    {NULL, NULL, NULL}
};

/* Shell startup */
void shell_start(void) {
    printf("========================================\n");
    printf("  ndrOS Shell v1.0\n");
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
        printf("  %-10s - %s\n", commands[i].name, commands[i].description);
        i++;
    }
    
    printf("\n");
    return 1;
}

static int cmd_clear(const char *args) {
    /* Clear screen */
    for (int i = 0; i < 25; i++) {
        printf("\n");
    }
    return 1;
}

static int cmd_echo(const char *args) {
    printf("%s\n", args);
    return 1;
}

static int cmd_ls(const char *args) {
    printf("Directory listing:\n");
    printf("  boot/\n");
    printf("  kernel/\n");
    printf("  drivers/\n");
    printf("  gui/\n");
    printf("  bin/\n");
    printf("  etc/\n");
    printf("  fs/\n");
    printf("\n");
    return 1;
}

static int cmd_mkdir(const char *args) {
    if (strlen(args) == 0) {
        printf("Usage: mkdir <directory>\n");
        return 1;
    }
    printf("Creating directory: %s\n", args);
    return 1;
}

static int cmd_cd(const char *args) {
    if (strlen(args) == 0) {
        printf("Usage: cd <directory>\n");
        return 1;
    }
    printf("Changed directory to: %s\n", args);
    return 1;
}

static int cmd_pwd(const char *args) {
    printf("/\n");
    return 1;
}

static int cmd_cat(const char *args) {
    if (strlen(args) == 0) {
        printf("Usage: cat <file>\n");
        return 1;
    }
    printf("File: %s\n", args);
    return 1;
}

static int cmd_sys(const char *args) {
    printf("\n=== System Information ===\n");
    printf("OS: ndrOS v1.0\n");
    printf("Kernel: 1.0.0\n");
    printf("Architecture: x86 32-bit\n");
    printf("Memory: 256 MB\n");
    printf("Uptime: 0 hours\n");
    printf("==========================\n\n");
    return 1;
}

static int cmd_gui(const char *args) {
    printf("\nStarting graphical environment...\n");
    return 0;  /* This would exit the shell to GUI */
}

static int cmd_shutdown(const char *args) {
    printf("\nShutting down system...\n");
    printf("Press any key to power off.\n");
    return 0;  /* Exit shell */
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
    /* Read character from keyboard - TODO: implement keyboard driver */
    return ' ';
}

void printf(const char *format, ...) {
    /* Implemented in kernel.c */
}
