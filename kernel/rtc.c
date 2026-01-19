#include "utils.h"
#include "../drivers/ports.h"
#include "../drivers/screen.h"
#include "rtc.h"

/* CMOS Registers */
#define CMOS_ADDRESS 0x70
#define CMOS_DATA    0x71

uint8_t get_rtc_register(int reg) {
    port_byte_out(CMOS_ADDRESS, reg);
    return port_byte_in(CMOS_DATA);
}

#define BCD_TO_BIN(val) ((val & 0x0F) + ((val >> 4) * 10))

Time get_time() {
    Time t;
    /* CMOS'tan verileri okur */
    // Okuma sırasında interrupt kapatmak veya status register kontrol etmek lazim ama şimdilik direkt okuyoruz
    t.second = BCD_TO_BIN(get_rtc_register(0x00));
    t.minute = BCD_TO_BIN(get_rtc_register(0x02));
    t.hour   = BCD_TO_BIN(get_rtc_register(0x04));
    t.day    = BCD_TO_BIN(get_rtc_register(0x07));
    t.month  = BCD_TO_BIN(get_rtc_register(0x08));
    t.year   = BCD_TO_BIN(get_rtc_register(0x09)) + 2000;
    
    return t;
}

void print_time() {
    Time t = get_time();
    
    char str[32];
    kprint("Date: ");
    itoa(t.year, str); kprint(str);
    kprint("/");
    itoa(t.month, str); kprint(str);
    kprint("/");
    itoa(t.day, str); kprint(str);
    
    kprint(" Time: ");
    itoa(t.hour, str); kprint(str);
    kprint(":");
    itoa(t.minute, str); kprint(str);
    kprint(":");
    itoa(t.second, str); kprint(str);
    kprint(" (UTC)\n");
}
