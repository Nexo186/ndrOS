/*
 * ndrOS PIC (Programmable Interrupt Controller)
 * Intel 8259A PIC initialization
 */

#include "kernel.h"

/* PIC I/O ports */
#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

/* PIC Initialization Control Words */
#define ICW1_ICW4 0x01
#define ICW1_SINGLE 0x02
#define ICW1_INTERVAL4 0x04
#define ICW1_LEVEL 0x08
#define ICW1_INIT 0x10

#define ICW4_8086 0x01
#define ICW4_AUTO 0x02
#define ICW4_BUF_SLAVE 0x08
#define ICW4_BUF_MASTER 0x0C
#define ICW4_SFNM 0x10

#define PIC_EOI 0x20

/* Initialize PIC */
void pic_initialize(void) {
    /* ICW1: Initialization */
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
    
    /* ICW2: Vector offsets */
    outb(PIC1_DATA, 0x20);  /* PIC1 vectors: 0x20-0x27 */
    outb(PIC2_DATA, 0x28);  /* PIC2 vectors: 0x28-0x2F */
    
    /* ICW3: Cascade configuration */
    outb(PIC1_DATA, 0x04);  /* PIC1 has slave on IRQ2 */
    outb(PIC2_DATA, 0x02);  /* PIC2 is cascaded on IRQ2 */
    
    /* ICW4: 8086 mode */
    outb(PIC1_DATA, ICW4_8086);
    outb(PIC2_DATA, ICW4_8086);
    
    /* OCW1: Unmask interrupts */
    outb(PIC1_DATA, 0x00);  /* Unmask all on PIC1 */
    outb(PIC2_DATA, 0x00);  /* Unmask all on PIC2 */
}

/* Send EOI (End of Interrupt) */
void pic_send_eoi(uint8_t irq) {
    if (irq >= 8) {
        outb(PIC2_COMMAND, PIC_EOI);
    }
    outb(PIC1_COMMAND, PIC_EOI);
}

/* Mask IRQ */
void pic_mask_irq(uint8_t irq) {
    uint16_t port;
    uint8_t value;
    
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    
    value = inb(port) | (1 << irq);
    outb(port, value);
}

/* Unmask IRQ */
void pic_unmask_irq(uint8_t irq) {
    uint16_t port;
    uint8_t value;
    
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    
    value = inb(port) & ~(1 << irq);
    outb(port, value);
}
