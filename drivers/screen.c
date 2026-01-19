#include "screen.h"
#include "ports.h"
#include "../kernel/utils.h"
#include "vga.h" // VGA fonksiyonlarını kullanacağız

/* Global İmleç Pozisyonu (Karakter cinsinden, Pixel değil) */
int cursor_col = 0;
int cursor_row = 0;

/* Ekran Boyutları (Karakter cinsinden) */
// 320 / 8 = 40
// 200 / 8 = 25
/* Ekran Boyutları screen.h dosyasından gelir */

/* Varsayılan Renkler */
#define TERM_FG WHITE
#define TERM_BG BLACK

void clear_screen() {
    vga_clear_screen(TERM_BG);
    cursor_col = 0;
    cursor_row = 0;
}

void kprint_backspace() {
    if (cursor_col > 0) {
        cursor_col--;
        // Oraya boşluk (kutu) çizerek sil
        // x = col * 8, y = row * 8
        vga_draw_char(' ', cursor_col * 8, cursor_row * 16, TERM_FG, TERM_BG);
    } else if (cursor_row > 0) {
        // Bir üst satırın sonuna git
        cursor_row--;
        cursor_col = MAX_COLS - 1;
        vga_draw_char(' ', cursor_col * 8, cursor_row * 16, TERM_FG, TERM_BG);
    }
}

/* Tek bir karakter bas ve imleci ilerlet */
void print_char(char c, int col, int row, int color_attr) {
    if (col >= MAX_COLS || row >= MAX_ROWS) {
        // Ekran taşması (Scrolling henüz yok, başa sarıyor veya duruyor)
        // Basit scrolling: En başa dön (Clear) yerine en alt satırda kalmak daha iyi
        // Şimdilik taşarsa başa dönsün (Basit Terminal)
        col = 0;
        row = 0;
    }
    
    // VGA sürücüsü ile çiz
    // Not: screen.c'de renk attribute integer gelir, VGA renkleri ile uyumlu olmayabilir.
    // Şimdilik color_attr parametresini VGA_COLOR olarak varsayıyoruz.
    // Eğer color_attr 0 gelirse varsayılan beyaz yapalım.
    int fg = (color_attr == 0) ? TERM_FG : color_attr;

    vga_draw_char(c, col * 8, row * 16, fg, TERM_BG);
}

void kprint_at_color(char *message, int col, int row, int color) {
    /* Belirli bir konuma renkli yaz */
    if (col >= 0 && row >= 0) {
        cursor_col = col;
        cursor_row = row;
    }
    
    int i = 0;
    while(message[i] != 0) {
        char c = message[i];
        
        if (c == '\n') {
            cursor_col = 0;
            cursor_row++;
        } else {
            print_char(c, cursor_col, cursor_row, color);
            cursor_col++;
            if (cursor_col >= MAX_COLS) {
                cursor_col = 0;
                cursor_row++;
            }
        }
        
        /* Sayfa sonuna geldik mi? */
        if (cursor_row >= MAX_ROWS) {
            // Basit Scroll: Ekranı silip başa dön
            // (İleride satırları yukarı kaydırma eklenebilir - memcpy ile pixel taşıma)
            // clear_screen(); // Ekranı silmek kullanıcıyı şaşırtır, şimdilik en üstten devam etsin
            
            // Scroll özelliği (Basit Hack):
            // Ekranı temizle ve cursor 0,0 yap.
            // Gerçek scroll için video belleğini kaydırmak lazım, vga.c'de scroll_up fonksiyonu gerek.
             cursor_row = 0; // Başa sar
             cursor_col = 0;
             vga_clear_screen(TERM_BG); // Temizle
        }
        
        i++;
    }
}

void kprint_at(char *message, int col, int row) {
    kprint_at_color(message, col, row, TERM_FG);
}

void kprint(char *message) {
    kprint_at(message, -1, -1);
}

void kprint_color(char *message, int color) {
    kprint_at_color(message, -1, -1, color);
}
