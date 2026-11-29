/*
 * ndrOS Keyboard Driver
 * PS/2 keyboard controller
 */

#include "../kernel/kernel.h"

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_CONTROL_PORT 0x64

#define KEYBOARD_STATUS_OUTPUT_BUFFER 0x01
#define KEYBOARD_STATUS_INPUT_BUFFER 0x02

#define KEYBOARD_CMD_READ_CONFIG 0x20
#define KEYBOARD_CMD_WRITE_CONFIG 0x60
#define KEYBOARD_CMD_DISABLE_SECOND_PORT 0xA7
#define KEYBOARD_CMD_DISABLE_FIRST_PORT 0xAD
#define KEYBOARD_CMD_ENABLE_SECOND_PORT 0xA8
#define KEYBOARD_WAIT_LIMIT 1000000u

/* Keyboard state */
static int shift_pressed = 0;
static int ctrl_pressed = 0;
static int alt_pressed = 0;
static volatile char key_queue[128];
static volatile unsigned int key_read = 0;
static volatile unsigned int key_write = 0;

/* Forward declarations */
static uint8_t keyboard_status(void);
static int keyboard_wait_input_clear(void);
static int keyboard_wait_output_full(void);
static uint8_t keyboard_read_data(void);
static void keyboard_write_data(uint8_t data);
static void keyboard_send_command(uint8_t cmd);
static void keyboard_handle_scancode(uint8_t scancode);
static void keyboard_on_key_pressed(uint8_t scancode);

/* Initialize keyboard */
void keyboard_controller_init(void) {
    /* Disable both ports. Every controller wait is bounded so boot can continue. */
    keyboard_send_command(KEYBOARD_CMD_DISABLE_SECOND_PORT);
    keyboard_send_command(KEYBOARD_CMD_DISABLE_FIRST_PORT);
    
    /* Flush output buffer */
    for (unsigned int i = 0; i < 32 &&
         (keyboard_status() & KEYBOARD_STATUS_OUTPUT_BUFFER); i++) {
        keyboard_read_data();
    }
    
    /* Read current config */
    keyboard_send_command(KEYBOARD_CMD_READ_CONFIG);
    uint8_t config = keyboard_wait_output_full() ? keyboard_read_data() : 0;
    
    /* Set config: enable interrupts, PS/2 translation */
    config |= 0x01;   /* Enable interrupt */
    config |= 0x40;   /* Enable set 1 scan-code translation */
    
    /* Write new config */
    keyboard_send_command(KEYBOARD_CMD_WRITE_CONFIG);
    keyboard_write_data(config);
    
    /* Enable first port */
    keyboard_send_command(0xAE); /* Enable first port */
}

/* Get keyboard status */
static uint8_t keyboard_status(void) {
    return inb(KEYBOARD_CONTROL_PORT);
}

static int keyboard_wait_input_clear(void) {
    for (uint32_t i = 0; i < KEYBOARD_WAIT_LIMIT; i++) {
        if (!(keyboard_status() & KEYBOARD_STATUS_INPUT_BUFFER)) {
            return 1;
        }
    }
    return 0;
}

static int keyboard_wait_output_full(void) {
    for (uint32_t i = 0; i < KEYBOARD_WAIT_LIMIT; i++) {
        if (keyboard_status() & KEYBOARD_STATUS_OUTPUT_BUFFER) {
            return 1;
        }
    }
    return 0;
}

static uint8_t keyboard_read_data(void) {
    return inb(KEYBOARD_DATA_PORT);
}

static void keyboard_write_data(uint8_t data) {
    if (keyboard_wait_input_clear()) {
        outb(KEYBOARD_DATA_PORT, data);
    }
}

static void keyboard_send_command(uint8_t cmd) {
    if (keyboard_wait_input_clear()) {
        outb(KEYBOARD_CONTROL_PORT, cmd);
    }
}

/* Handle keyboard interrupt */
void keyboard_interrupt_handler(void) {
    if (!(keyboard_status() & KEYBOARD_STATUS_OUTPUT_BUFFER)) {
        return;
    }
    keyboard_handle_scancode(inb(KEYBOARD_DATA_PORT));
}

static void keyboard_handle_scancode(uint8_t scancode) {
    /* Process scancode */
    switch (scancode) {
        case 0x2A: shift_pressed = 1; break;
        case 0xAA: shift_pressed = 0; break;
        case 0x1D: ctrl_pressed = 1; break;
        case 0x9D: ctrl_pressed = 0; break;
        case 0x38: alt_pressed = 1; break;
        case 0xB8: alt_pressed = 0; break;
        default:
            if (scancode < 0x80) {
                /* Key pressed */
                keyboard_on_key_pressed(scancode);
            }
            break;
    }
}

char keyboard_getchar(void) {
    while (key_read == key_write) {
        /* Sleep until IRQ1 or the periodic PIT wakes us; avoid a hot spin. */
        asm volatile("sti; hlt" : : : "memory");

        /* Poll once after a timer wake in case IRQ1 was not delivered. */
        if (key_read == key_write) {
            asm volatile("cli" : : : "memory");
            if ((key_read == key_write) &&
                (keyboard_status() & KEYBOARD_STATUS_OUTPUT_BUFFER)) {
                keyboard_handle_scancode(inb(KEYBOARD_DATA_PORT));
            }
            asm volatile("sti" : : : "memory");
        }
    }
    char c = key_queue[key_read];
    key_read = (key_read + 1) % sizeof(key_queue);
    return c;
}

/* Key press handler */
static void keyboard_on_key_pressed(uint8_t scancode) {
    static const char scancode_map[] = {
        '\0', '\x1B', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
        '-', '=', '\b', '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',
        'o', 'p', '[', ']', '\n', '\0', 'a', 's', 'd', 'f', 'g', 'h',
        'j', 'k', 'l', ';', '\'', '`', '\0', '\\', 'z', 'x', 'c', 'v',
        'b', 'n', 'm', ',', '.', '/', '\0', '*', '\0', ' '
    };
    
    if (scancode < sizeof(scancode_map)) {
        char c = scancode_map[scancode];
        if (shift_pressed && c >= 'a' && c <= 'z') {
            c -= 32;  /* Convert to uppercase */
        }
        
        if (c) {
            unsigned int next = (key_write + 1) % sizeof(key_queue);
            if (next != key_read) {
                key_queue[key_write] = c;
                key_write = next;
            }
        }
    }
}
