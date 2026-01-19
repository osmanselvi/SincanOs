#ifndef IDT_H
#define IDT_H

#include <stdint.h>

/* Segment selectors */
#define KERNEL_CS 0x08

/* IDT entry yapısı */
typedef struct {
    uint16_t low_offset;  /* Handler fonksiyonun alt 16 biti */
    uint16_t sel;         /* Kernel segment seçicisi */
    uint8_t always0;
    /* Bit 7: Present
     * Bit 5-6: Privilege (0=kernel..3=user)
     * Bit 0-4: Type (Example 0xE = 32-bit interrupt gate) */
    uint8_t flags; 
    uint16_t high_offset; /* Handler fonksiyonun üst 16 biti */
} __attribute__((packed)) idt_gate_t;

/* IDT pointer yapısı (lidt komutu için) */
typedef struct {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) idt_register_t;

#define IDT_ENTRIES 256
extern idt_gate_t idt[IDT_ENTRIES];
extern idt_register_t idt_reg;

/* Fonksiyonlar */
void set_idt_gate(int n, uint32_t handler);
void set_idt();

#endif
