/*
 * ndrOS x86-64 8259A PIC driver.
 * Remaps the PIC to vectors 32-47 and unmasks only the IRQs we handle.
 */

#include <stdint.h>

#include "pic.h"
#include "io.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

#define ICW1_INIT 0x10
#define ICW1_ICW4 0x01
#define ICW4_8086 0x01
#define PIC_EOI 0x20
#define PIC_READ_ISR 0x0B

void pic_init(void) {
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);

    outb(PIC1_DATA, 0x20);  /* master vectors 0x20-0x27 */
    outb(PIC2_DATA, 0x28);  /* slave vectors 0x28-0x2F */

    outb(PIC1_DATA, 0x04);  /* slave is cascaded on IRQ2 */
    outb(PIC2_DATA, 0x02);

    outb(PIC1_DATA, ICW4_8086);
    outb(PIC2_DATA, ICW4_8086);

    /* IRQ0 (PIT) and IRQ1 (keyboard) enabled; everything else masked. */
    outb(PIC1_DATA, 0xFC);
    outb(PIC2_DATA, 0xFF);
}

static uint8_t pic_read_isr(uint16_t command_port) {
    outb(command_port, PIC_READ_ISR);
    return inb(command_port);
}

void pic_send_eoi(uint8_t irq) {
    if (irq >= 8) {
        uint8_t slave_isr = pic_read_isr(PIC2_COMMAND);
        if (!(slave_isr & (1 << (irq - 8)))) {
            /* Spurious slave IRQ: acknowledge only the master. */
            outb(PIC1_COMMAND, PIC_EOI);
            return;
        }
        outb(PIC2_COMMAND, PIC_EOI);
    } else {
        uint8_t master_isr = pic_read_isr(PIC1_COMMAND);
        if (!(master_isr & (1 << irq))) {
            /* Spurious master IRQ: do not acknowledge it. */
            return;
        }
    }
    outb(PIC1_COMMAND, PIC_EOI);
}

void pic_mask_irq(uint8_t irq) {
    uint16_t port = irq < 8 ? PIC1_DATA : PIC2_DATA;
    uint8_t bit = (uint8_t)(irq < 8 ? irq : irq - 8);
    outb(port, inb(port) | (uint8_t)(1u << bit));
}

void pic_unmask_irq(uint8_t irq) {
    uint16_t port = irq < 8 ? PIC1_DATA : PIC2_DATA;
    uint8_t bit = (uint8_t)(irq < 8 ? irq : irq - 8);
    outb(port, inb(port) & (uint8_t)~(1u << bit));
}
