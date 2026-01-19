#ifndef MOUSE_H
#define MOUSE_H

#include <stdint.h>
#include "ports.h"
#include "../cpu/isr.h"
#include "screen.h"
#include "vga.h"

/* Fare Durum Yapısı (Global) */
typedef struct {
    int x, y;
    int left_button;
    int right_button;
    int scroll_wheel;
} MouseState;

void init_mouse();
void mouse_reset_background(); // Arkaplan bufferını geçersiz kıl

#endif
