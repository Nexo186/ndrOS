/*
 * ndrOS Timer Driver
 * PIT (Programmable Interval Timer) driver
 */

#include "../kernel/kernel.h"

/* PIT ports */
#define PIT_CHANNEL_0 0x40
#define PIT_CHANNEL_1 0x41
#define PIT_CHANNEL_2 0x42
#define PIT_CONTROL 0x43

/* PIT base frequency */
#define PIT_BASE_FREQUENCY 1193182

/* Timer state */
static volatile uint32_t tick_count = 0;
static uint32_t pit_frequency = 1000;

/* Forward declarations */
static void on_second_elapsed(void);

/* Initialize PIT */
void pit_initialize(uint32_t frequency) {
    pit_frequency = frequency;
    
    /* Calculate divisor */
    uint16_t divisor = PIT_BASE_FREQUENCY / frequency;
    
    /* Send command: Channel 0, Lobyte/Hibyte, Mode 3 (Square wave) */
    outb(PIT_CONTROL, 0x36);
    
    /* Send divisor */
    outb(PIT_CHANNEL_0, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL_0, (uint8_t)((divisor >> 8) & 0xFF));
}

/* Timer interrupt handler */
void timer_interrupt_handler(void) {
    tick_count++;
    
    /* Perform periodic tasks */
    if (tick_count % pit_frequency == 0) {
        /* One second elapsed */
        on_second_elapsed();
    }
}

/* Get system ticks */
uint32_t timer_get_ticks(void) {
    return tick_count;
}

/* Get system time in milliseconds */
uint32_t timer_get_milliseconds(void) {
    return (tick_count * 1000) / pit_frequency;
}

uint32_t timer_get_seconds(void) {
    return tick_count / pit_frequency;
}

/* Sleep for milliseconds */
void timer_sleep(uint32_t ms) {
    uint32_t start = timer_get_milliseconds();
    uint32_t end = start + ms;
    
    while (timer_get_milliseconds() < end) {
        /* Busy wait */
        asm volatile("hlt");
    }
}

/* Called every second */
static void on_second_elapsed(void) {
    /* Update system clock, perform maintenance tasks, etc. */
}
