/*
 * ndrOS x86-64 PS/2 keyboard driver.
 */

#ifndef NDROS_X86_64_KEYBOARD_H
#define NDROS_X86_64_KEYBOARD_H

void keyboard_init(void);
void keyboard_irq(void);

/* Drain the PS/2 controller without interrupts (used until the APIC path
 * is available). Safe to mix with the IRQ handler. */
void keyboard_poll(void);

/* Non-blocking: returns 1 and stores a character when one is queued. */
int keyboard_pop(char *out);

#endif /* NDROS_X86_64_KEYBOARD_H */
