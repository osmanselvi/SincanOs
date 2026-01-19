#ifndef VGA_H
#define VGA_H

#include "../drivers/ports.h"

#define VGA_WIDTH 640
#define VGA_HEIGHT 480

// Renk Kodları (256 Renk Modunda ilk 16 renk aynıdır)
#define BLACK 0
#define BLUE 1
#define GREEN 2
#define CYAN 3
#define RED 4
#define MAGENTA 5
#define BROWN 6
#define LIGHT_GREY 7
#define DARK_GREY 8
#define LIGHT_BLUE 9
#define LIGHT_GREEN 10
#define LIGHT_CYAN 11
#define LIGHT_RED 12
#define LIGHT_MAGENTA 13
#define YELLOW 14
#define WHITE 15

void vga_init();
void vga_exit();
void put_pixel(int x, int y, int color);
int get_pixel(int x, int y);
void draw_rect(int x, int y, int w, int h, int color);
void vga_clear_screen(int color);
void vga_draw_char(char c, int x, int y, int color, int bgcolor);
void vga_draw_string(char *str, int x, int y, int color, int bgcolor);

#endif
