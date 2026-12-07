/*
 * ndrOS x86-64 COM1 serial driver.
 */

#ifndef NDROS_X86_64_SERIAL_H
#define NDROS_X86_64_SERIAL_H

void serial_init(void);
void serial_putc(char c);
int serial_has_input(void);
char serial_getc(void);

#endif /* NDROS_X86_64_SERIAL_H */
