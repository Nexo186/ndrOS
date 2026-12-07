/*
 * ndrOS x86-64 PIT (programmable interval timer) driver.
 */

#ifndef NDROS_X86_64_PIT_H
#define NDROS_X86_64_PIT_H

#include <stdint.h>

void pit_init(uint32_t frequency_hz);
void pit_tick(void);
uint64_t pit_ticks(void);
uint64_t pit_seconds(void);

#endif /* NDROS_X86_64_PIT_H */
