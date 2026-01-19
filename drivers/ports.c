#include "ports.h"

/**
 * Belirtilen porttan bir byte oku
 */
unsigned char port_byte_in(unsigned short port) {
    unsigned char result;
    /* Inline assembler syntax
     * "=a" (result) : AL register'ındaki değeri result değişkenine ata
     * "d" (port) : DX register'ına port numarasını yükle
     */
    __asm__("in %%dx, %%al" : "=a" (result) : "d" (port));
    return result;
}

/**
 * Belirtilen porta bir byte yaz
 */
void port_byte_out(unsigned short port, unsigned char data) {
    /* "a" (data) : AL register'ına veriyi yükle
     * "d" (port) : DX register'ına port numarasını yükle
     * "out %%al, %%dx" : AL'deki veriyi DX'teki porta gönder
     */
    __asm__("out %%al, %%dx" : : "a" (data), "d" (port));
}

unsigned short port_word_in(unsigned short port) {
    unsigned short result;
    __asm__("in %%dx, %%ax" : "=a" (result) : "d" (port));
    return result;
}

void port_word_out(unsigned short port, unsigned short data) {
    __asm__("out %%ax, %%dx" : : "a" (data), "d" (port));
}
