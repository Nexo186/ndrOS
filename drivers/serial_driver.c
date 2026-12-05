/*
 * ndrOS Serial Driver
 * COM1 output for headless diagnostics and log capture.
 */

#include "../kernel/kernel.h"

#define COM1 0x3F8

/* 16550 UART registers, offsets from the port base */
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
#define UART_FCR_OFF  0x00
#define UART_MCR_DTR_RTS 0x03
#define UART_LSR_TX_EMPTY 0x20

static int serial_ready = 0;

/* Initialize COM1 at 115200 baud, 8N1, polled output only. */
void serial_init(void) {
    outb(COM1 + UART_IER, 0x00);        /* No UART interrupts; TX is polled. */
    outb(COM1 + UART_LCR, UART_LCR_DLAB);
    outb(COM1 + UART_DLL, 0x01);        /* Divisor 1 = 115200 baud. */
    outb(COM1 + UART_DLM, 0x00);
    outb(COM1 + UART_LCR, UART_LCR_8N1);
    outb(COM1 + UART_FCR, UART_FCR_OFF); /* Keep the UART in simple 16550 mode. */
    outb(COM1 + UART_MCR, UART_MCR_DTR_RTS);
    serial_ready = 1;
}

/* Write one character, expanding newlines to CRLF for terminal capture. */
void serial_putchar(char c) {
    if (!serial_ready) {
        return;
    }

    if (c == '\n') {
        serial_putchar('\r');
    }

    /*
     * Wait for the transmit holding register. The wait is bounded and a
     * timeout disables serial output for good: a wedged UART must never
     * slow the kernel down or hang it.
     */
    uint32_t spin = 0;
    while (spin < 100000) {
        if (inb(COM1 + UART_LSR) & UART_LSR_TX_EMPTY) {
            break;
        }
        spin++;
    }
    if (spin == 100000) {
        serial_ready = 0;
        return;
    }
    outb(COM1, c);
}
