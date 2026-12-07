/*
 * ndrOS x86-64 COM1 serial driver.
 * Polled 115200 8N1 output and input for headless diagnostics.
 */

#include "serial.h"
#include "io.h"

#define COM1 0x3F8

#define UART_DATA 0
#define UART_IER  1
#define UART_FCR  2
#define UART_LCR  3
#define UART_MCR  4
#define UART_LSR  5
#define UART_DLL  0
#define UART_DLM  1

#define UART_LCR_DLAB 0x80
#define UART_LCR_8N1  0x03
#define UART_MCR_DTR_RTS 0x03
#define UART_LSR_RX_READY 0x01
#define UART_LSR_TX_EMPTY 0x20

void serial_init(void) {
    outb(COM1 + UART_IER, 0x00);        /* No UART interrupts; polled I/O. */
    outb(COM1 + UART_LCR, UART_LCR_DLAB);
    outb(COM1 + UART_DLL, 0x01);        /* Divisor 1 = 115200 baud. */
    outb(COM1 + UART_DLM, 0x00);
    outb(COM1 + UART_LCR, UART_LCR_8N1);
    outb(COM1 + UART_FCR, 0x00);        /* Simple 16550 mode, no FIFO. */
    outb(COM1 + UART_MCR, UART_MCR_DTR_RTS);
}

void serial_putc(char c) {
    if (c == '\n') {
        serial_putc('\r');
    }

    /* Bounded wait: a wedged UART must not hang the kernel. */
    for (uint32_t spin = 0; spin < 100000; spin++) {
        if (inb(COM1 + UART_LSR) & UART_LSR_TX_EMPTY) {
            break;
        }
    }
    outb(COM1, (uint8_t)c);
}

int serial_has_input(void) {
    return (inb(COM1 + UART_LSR) & UART_LSR_RX_READY) != 0;
}

char serial_getc(void) {
    while (!serial_has_input()) {
        __asm__ volatile("pause");
    }
    return (char)inb(COM1 + UART_DATA);
}
