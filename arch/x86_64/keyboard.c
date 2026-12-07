/*
 * ndrOS x86-64 PS/2 keyboard driver.
 *
 * IRQ1 fills a single-producer/single-consumer ring buffer; the shell drains
 * it. Scancode set 1 (controller translation enabled) is used.
 */

#include <stdint.h>

#include "keyboard.h"
#include "io.h"

#define DATA_PORT 0x60
#define STATUS_PORT 0x64

#define STATUS_OUTPUT_FULL 0x01
#define STATUS_INPUT_FULL  0x02

#define CMD_DISABLE_1    0xAD
#define CMD_ENABLE_1     0xAE
#define CMD_DISABLE_2    0xA7
#define CMD_READ_CONFIG  0x20
#define CMD_WRITE_CONFIG 0x60

#define WAIT_LIMIT 1000000u

#define QUEUE_SIZE 128

static volatile char queue[QUEUE_SIZE];
static volatile unsigned int queue_head = 0; /* consumer */
static volatile unsigned int queue_tail = 0; /* producer */

static int shift_down = 0;
static int extended_prefix = 0;

static uint8_t controller_status(void) {
    return inb(STATUS_PORT);
}

static int wait_input_clear(void) {
    for (uint32_t i = 0; i < WAIT_LIMIT; i++) {
        if (!(controller_status() & STATUS_INPUT_FULL)) {
            return 1;
        }
    }
    return 0;
}

static int wait_output_full(void) {
    for (uint32_t i = 0; i < WAIT_LIMIT; i++) {
        if (controller_status() & STATUS_OUTPUT_FULL) {
            return 1;
        }
    }
    return 0;
}

static void write_data(uint8_t value) {
    if (wait_input_clear()) {
        outb(DATA_PORT, value);
    }
}

static void write_command(uint8_t command) {
    if (wait_input_clear()) {
        outb(STATUS_PORT, command);
    }
}

void keyboard_init(void) {
    write_command(CMD_DISABLE_2);
    write_command(CMD_DISABLE_1);

    /* Flush pending controller output. */
    for (unsigned int i = 0; i < 32 && (controller_status() & STATUS_OUTPUT_FULL); i++) {
        (void)inb(DATA_PORT);
    }

    write_command(CMD_READ_CONFIG);
    uint8_t config = wait_output_full() ? inb(DATA_PORT) : 0;
    config |= 0x01;  /* keyboard interrupt */
    config |= 0x40;  /* scancode translation to set 1 */
    write_command(CMD_WRITE_CONFIG);
    write_data(config);

    write_command(CMD_ENABLE_1);
}

static void enqueue(char c) {
    unsigned int next = (queue_tail + 1) % QUEUE_SIZE;
    if (next == queue_head) {
        return; /* full: drop */
    }
    queue[queue_tail] = c;
    queue_tail = next;
}

static const char scancode_map[] = {
    '\0', '\x1B', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
    '-', '=', '\b', '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',
    'o', 'p', '[', ']', '\n', '\0', 'a', 's', 'd', 'f', 'g', 'h',
    'j', 'k', 'l', ';', '\'', '`', '\0', '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm', ',', '.', '/', '\0', '*', '\0', ' '
};

static void handle_scancode(uint8_t scancode) {
    if (scancode == 0xE0) {
        extended_prefix = 1;
        return;
    }
    if (extended_prefix) {
        /* Extended keys (arrows, keypad, etc.) are not mapped yet. */
        extended_prefix = 0;
        return;
    }

    if (scancode == 0x2A) {
        shift_down = 1;
        return;
    }
    if (scancode == 0xAA) {
        shift_down = 0;
        return;
    }
    if (scancode & 0x80) {
        return; /* key release */
    }
    if (scancode >= sizeof(scancode_map)) {
        return;
    }

    char c = scancode_map[scancode];
    if (shift_down && c >= 'a' && c <= 'z') {
        c = (char)(c - 32);
    }
    if (c != '\0') {
        enqueue(c);
    }
}

void keyboard_irq(void) {
    if (!(controller_status() & STATUS_OUTPUT_FULL)) {
        return;
    }
    handle_scancode(inb(DATA_PORT));
}

void keyboard_poll(void) {
    /* Drain at most one byte per call; the controller has a single-byte
     * output buffer and the shell calls this in a loop. */
    if (controller_status() & STATUS_OUTPUT_FULL) {
        handle_scancode(inb(DATA_PORT));
    }
}

int keyboard_pop(char *out) {
    unsigned int head = queue_head;
    if (head == queue_tail) {
        return 0;
    }
    *out = queue[head];
    queue_head = (head + 1) % QUEUE_SIZE;
    return 1;
}
