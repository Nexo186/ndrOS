/*
 * ndrOS x86-64 PIT driver, channel 0 in mode 3 at a fixed frequency.
 */

#include <stdint.h>

#include "pit.h"
#include "io.h"

#define PIT_CHANNEL_0 0x40
#define PIT_CONTROL   0x43
#define PIT_BASE_FREQUENCY 1193182u

static volatile uint64_t ticks = 0;
static uint32_t tick_frequency = 100;

void pit_init(uint32_t frequency_hz) {
    if (frequency_hz == 0) {
        frequency_hz = 100;
    }
    tick_frequency = frequency_hz;

    uint32_t divisor = PIT_BASE_FREQUENCY / frequency_hz;
    if (divisor > 0xFFFF) {
        divisor = 0xFFFF;
    }

    outb(PIT_CONTROL, 0x36); /* channel 0, lo/hi byte, mode 3, binary */
    outb(PIT_CHANNEL_0, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL_0, (uint8_t)((divisor >> 8) & 0xFF));
}

void pit_tick(void) {
    ticks++;
}

uint64_t pit_ticks(void) {
    return ticks;
}

uint64_t pit_seconds(void) {
    return ticks / tick_frequency;
}
