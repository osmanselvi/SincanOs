#ifndef SCREEN_H
#define SCREEN_H

#include "vga.h" // VGA renklerini al

#define VIDEO_ADDRESS 0xA0000 // Grafik Belleği
#define MAX_ROWS 30 // 480px / 16px
#define MAX_COLS 80 // 640px / 8px

// VGA Renklerine Eşleme
#define WHITE_ON_BLACK WHITE
#define RED_ON_BLACK RED
#define GREEN_ON_BLACK GREEN
#define BLUE_ON_BLACK BLUE
#define YELLOW_ON_BLACK YELLOW

/* Kernel API for screen */
void clear_screen();
void kprint_at(char *message, int col, int row);
void kprint(char *message);
void kprint_color(char *message, int color);
void kprint_backspace();
void kprint_at_color(char *message, int col, int row, int color_attr);

#endif
