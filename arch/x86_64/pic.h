/*
 * ndrOS x86-64 8259A PIC driver.
 */

#ifndef NDROS_X86_64_PIC_H
#define NDROS_X86_64_PIC_H

#include <stdint.h>

void pic_init(void);
void pic_send_eoi(uint8_t irq);
void pic_mask_irq(uint8_t irq);
void pic_unmask_irq(uint8_t irq);

#endif /* NDROS_X86_64_PIC_H */
