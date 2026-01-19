#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

void init_keyboard();
extern volatile char last_key;
extern volatile uint8_t last_scancode;

char get_last_key();
uint8_t get_last_scancode();
void reset_last_key();
void set_shell_mode(int mode);

#endif
