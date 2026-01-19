#include "timer.h"
#include "../cpu/isr.h"
#include "../drivers/ports.h"
#include "../kernel/utils.h"
#include "../drivers/screen.h"

volatile uint32_t tick = 0;

static void timer_callback(registers_t regs) {
    tick++;
    /* Debug: Timer çalışıyor mu? Sağ üst köşeye nokta koy */
    // kprint_at(".", 79, 0); 
    /* Çok hızlı olacağı için yorumda bıraktım ama denenebilir */
    (void)regs;
}

void init_timer(uint32_t freq) {
    register_interrupt_handler(32, timer_callback); /* IRQ0 -> Int 32 */

    /* Programmable Interval Timer (PIT) */
    uint32_t divisor = 1193180 / freq;
    uint8_t low  = (uint8_t)(divisor & 0xFF);
    uint8_t high = (uint8_t)( (divisor >> 8) & 0xFF);

    port_byte_out(0x43, 0x36); /* Command port */
    port_byte_out(0x40, low);
    port_byte_out(0x40, high);
}

uint32_t get_tick_count() {
    return tick;
}

void sleep(uint32_t ticks) {
    uint32_t eticks = tick + ticks;
    while(tick < eticks);
}
