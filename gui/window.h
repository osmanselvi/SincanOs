#ifndef WINDOW_H
#define WINDOW_H

#define MAX_WINDOWS 10
#define MAX_ICONS 5

typedef struct {
    int id;
    int x, y;
    int width, height;
    char title[32];
    int active; // 1: Görünür, 0: Kapalı
    int dragging; // Sürükleniyor mu?
    int drag_offset_x, drag_offset_y;
    char content[1024]; // Pencereye özel veri (Metin editörü vs için)
} Window;

typedef struct {
    int id;
    int x, y;
    char label[16];
    char command[16]; // Çalıştırılacak komut (WIN, PONG vs)
} Icon;

void init_gui();
void create_icon(char *label, char *command, int x, int y);
void create_window(char *title, int x, int y, int w, int h);
void draw_windows();
void draw_icons();
int gui_update(); 

#endif
