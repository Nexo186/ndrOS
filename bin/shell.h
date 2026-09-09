/*
 * ndrOS Shell Header
 * Shell definitions and function prototypes
 */

#ifndef SHELL_H
#define SHELL_H

#include "../kernel/kernel.h"

/* Shell functions */
void shell_start(void);
void shell_spawn(void);

/* Command execution */
int read_line(char *buffer, int max_length);
int parse_command(const char *input, char *cmd, char *args);
int execute_command(const char *input);

/* String utilities */
int strlen(const char *str);
int strcmp(const char *s1, const char *s2);

/* I/O */
char read_char(void);
void printf(const char *format, ...);

#endif /* SHELL_H */
