#include "window.h"
#include "../drivers/vga.h"
#include "../drivers/mouse.h"
#include "../drivers/screen.h"
#include "../kernel/utils.h"
#include "../kernel/rtc.h"  
#include "../fs/fs.h"       

#define WIN_BG_COLOR WHITE       
#define WIN_TITLE_BG BLUE        
#define WIN_TITLE_FG WHITE       
#define WIN_BORDER   BLACK       
#define DESKTOP_BG   3           

Window windows[MAX_WINDOWS];
Icon icons[MAX_ICONS];
int window_count = 0;
int icon_count = 0;

void init_gui() {
    window_count = 0;
    icon_count = 0;
    for(int i=0; i<MAX_WINDOWS; i++) {
        windows[i].active = 0;
        windows[i].dragging = 0;
    }
}

void create_icon(char *label, char *command, int x, int y) {
    if (icon_count >= MAX_ICONS) return;
    int id = icon_count;
    icons[id].id = id;
    icons[id].x = x;
    icons[id].y = y;
    strcpy(icons[id].label, label);
    strcpy(icons[id].command, command);
    icon_count++;
}

void create_window(char *title, int x, int y, int w, int h) {
    if (window_count >= MAX_WINDOWS) return;
    
    int id = window_count;
    windows[id].id = id;
    windows[id].x = x;
    windows[id].y = y;
    windows[id].width = w;
    windows[id].height = h;
    strcpy(windows[id].title, title);
    windows[id].active = 1;
    windows[id].dragging = 0;
    
    if (strcmp(title, "Not Defteri") == 0) {
        strcpy(windows[id].content, "Bu bir ornek metindir.");
    } else {
        windows[id].content[0] = 0;
    }
    
    window_count++;
}

void draw_window_content(Window *win) {
    int content_x = win->x + 4;
    int content_y = win->y + 24; 
    
    if (strcmp(win->title, "Saat") == 0) {
        Time t = get_time();
        char h[4], m[4], s[4];
        itoa(t.hour, h); itoa(t.minute, m); itoa(t.second, s);
        
        int tx = content_x + 10;
        int ty = content_y + 10;
        vga_draw_string(h, tx, ty, BLACK, WIN_BG_COLOR);
        vga_draw_string(":", tx+20, ty, BLACK, WIN_BG_COLOR);
        vga_draw_string(m, tx+35, ty, BLACK, WIN_BG_COLOR);
        vga_draw_string(":", tx+55, ty, BLACK, WIN_BG_COLOR);
        vga_draw_string(s, tx+70, ty, BLACK, WIN_BG_COLOR);
    }
    else if (strcmp(win->title, "Dosya Yoneticisi") == 0) {
         char buffer[2048];
         get_file_list_string(buffer); // Dosya listesini al (newline ile ayrılmış)
         
         // Satır satır çiz
         int cy = content_y;
         int i = 0;
         char line[32];
         int k = 0;
         while(buffer[i]) {
             if (buffer[i] == '\n') {
                 line[k] = 0;
                 vga_draw_string(line, content_x, cy, BLACK, WIN_BG_COLOR);
                 cy += 16;
                 k = 0;
             } else {
                 line[k++] = buffer[i];
             }
             i++;
         }
    }
    else if (strcmp(win->title, "Not Defteri") == 0) {
        // Content'i bas
        if (strlen(win->content) > 0) {
            vga_draw_string(win->content, content_x, content_y, BLACK, WIN_BG_COLOR);
        } else {
            vga_draw_string("(Bos Dosya)", content_x, content_y, DARK_GREY, WIN_BG_COLOR);
        }
    }
}

void draw_single_window(Window *win) {
    if (!win->active) return;
    
    int x = win->x;
    int y = win->y;
    int w = win->width;
    int h = win->height;
    
    draw_rect(x, y, w, h, WIN_BG_COLOR);
    draw_rect(x, y, w, 22, WIN_TITLE_BG);
    vga_draw_string(win->title, x + 8, y + 4, WIN_TITLE_FG, WIN_TITLE_BG);
    
    int close_x = x + w - 20;
    draw_rect(close_x, y + 2, 18, 18, RED);
    vga_draw_string("X", close_x + 5, y + 4, WHITE, RED);
    
    draw_window_content(win);
}

void draw_icons() {
    for(int i=0; i<icon_count; i++) {
        int x = icons[i].x;
        int y = icons[i].y;
        
        draw_rect(x, y, 32, 32, BLACK); 
        draw_rect(x+1, y+1, 30, 30, LIGHT_BLUE); 
        
        int icon_color = YELLOW;
        if (strcmp(icons[i].command, "PONG") == 0) icon_color = GREEN;
        if (strcmp(icons[i].command, "SNAKE") == 0) icon_color = RED;
        
        draw_rect(x+4, y+4, 24, 24, icon_color);
        vga_draw_string(icons[i].label, x, y+34, WHITE, DESKTOP_BG);
    }
}

void draw_windows() {
    draw_icons();
    for(int i=0; i<window_count; i++) {
        draw_single_window(&windows[i]);
    }
}

extern volatile int run_pong;
extern volatile int run_snake;
extern volatile int run_gui; 
extern volatile int return_to_gui; 

extern MouseState mouse_state;
int prev_mouse_x = 0;
int prev_mouse_y = 0;
int prev_lbtn = 0;

int gui_update() {
    int mx = mouse_state.x;
    int my = mouse_state.y;
    int lbtn = mouse_state.left_button;
    
    int moved = (mx != prev_mouse_x || my != prev_mouse_y);
    int clicked = (lbtn == 1 && prev_lbtn == 0); 
    int released = (lbtn == 0 && prev_lbtn == 1); 
    
    int window_hit = 0;

    for(int i=window_count-1; i>=0; i--) {
        Window *win = &windows[i];
        if (!win->active) continue;
        
        if (mx >= win->x && mx <= win->x + win->width &&
            my >= win->y && my <= win->y + win->height) {
            
            window_hit = 1;

            if (clicked) {
                if (my <= win->y + 22) {
                    int close_x = win->x + win->width - 20;
                    if (mx >= close_x) {
                        win->active = 0; 
                        asm volatile("cli");
                        vga_clear_screen(3); 
                        draw_windows();
                        mouse_reset_background();
                        asm volatile("sti");
                    } else {
                        win->dragging = 1;
                        win->drag_offset_x = mx - win->x;
                        win->drag_offset_y = my - win->y;
                    }
                }
            }
            break; 
        }
    }
    
    if (clicked && !window_hit) {
        for(int i=0; i<icon_count; i++) {
            int ix = icons[i].x;
            int iy = icons[i].y;
            if (mx >= ix && mx <= ix + 32 && my >= iy && my <= iy + 32) {
                if (strcmp(icons[i].command, "PONG") == 0) {
                     run_gui = 0; 
                     run_pong = 1;
                     return_to_gui = 1;
                     return 0; // EXIT GUI
                } else if (strcmp(icons[i].command, "SNAKE") == 0) {
                     run_gui = 0; 
                     run_snake = 1;
                     return_to_gui = 1;
                     return 0; // EXIT GUI
                }
            }
        }
    }
    
    if (lbtn == 1 && moved) { 
        int need_redraw = 0;
        for(int i=0; i<window_count; i++) {
            Window *win = &windows[i];
            if (win->dragging) {
                win->x = mx - win->drag_offset_x;
                win->y = my - win->drag_offset_y;
                need_redraw = 1;
            }
        }
        
        if (need_redraw) {
            asm volatile("cli");
            vga_clear_screen(3); 
            draw_windows();
            mouse_reset_background();
            asm volatile("sti");
        }
    }
    
    if (released) {
        for(int i=0; i<window_count; i++) {
            windows[i].dragging = 0;
        }
    }
    
    prev_mouse_x = mx;
    prev_mouse_y = my;
    prev_lbtn = lbtn;
    
    return 1; // CONTINUE
}
