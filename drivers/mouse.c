#include "mouse.h"
#include "../kernel/utils.h"

#define IRQ12 44

MouseState mouse_state = {320, 240, 0, 0, 0}; 
uint8_t mouse_cycle = 0;     
int8_t mouse_byte[3];        

/* MOUSE CURSOR BITMAP (12x18) 
   Basit Bir Ok İşareti
   1 = Sınır (Siyah), 2 = İç (Beyaz), 0 = Şeffaf
*/
#define CURSOR_W 12
#define CURSOR_H 18

// Basit ok şekli (X=1, O=2, .=0)
// Performans için sadece 0 olmayanları işlemeliyiz.
// Şimdilik daha basit bir "Hardcoded" çizim yapacağım.

int prev_x = 320;
int prev_y = 240;
int first_run = 1;

// İmlecin altındaki arkaplanı saklamak için buffer (12 * 18 = 216 int)
int saved_bg[CURSOR_W * CURSOR_H];

// Cursor Pixel Data (0: Transparent, 1: Black Border, 2: White Fill)
// Bu veri yapısı interrupt içinde yavaş kalabilir, o yüzden döngü içinde logic (if/else) ile çizmek daha hızlı olabilir.
// Ama array okumak daha temiz.
unsigned char mouse_pointer[] = {
    1,1,0,0,0,0,0,0,0,0,0,0,
    1,2,1,0,0,0,0,0,0,0,0,0,
    1,2,2,1,0,0,0,0,0,0,0,0,
    1,2,2,2,1,0,0,0,0,0,0,0,
    1,2,2,2,2,1,0,0,0,0,0,0,
    1,2,2,2,2,2,1,0,0,0,0,0,
    1,2,2,2,2,2,2,1,0,0,0,0,
    1,2,2,2,2,2,2,2,1,0,0,0,
    1,2,2,2,2,2,2,2,2,1,0,0,
    1,2,2,2,2,2,1,1,1,1,0,0,
    1,2,2,2,1,2,1,0,0,0,0,0,
    1,2,1,0,1,2,1,0,0,0,0,0,
    1,1,0,0,0,1,2,1,0,0,0,0,
    0,0,0,0,0,1,2,1,0,0,0,0,
    0,0,0,0,0,0,1,2,1,0,0,0,
    0,0,0,0,0,0,1,1,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0
};

void mouse_wait(uint8_t type) {
    uint32_t time_out = 100000;
    if (type == 0) {
        while (time_out--) { if ((port_byte_in(0x64) & 1) == 1) return; }
    } else {
        while (time_out--) { if ((port_byte_in(0x64) & 2) == 0) return; }
    }
}

void mouse_write(uint8_t a_write) {
    mouse_wait(1); port_byte_out(0x64, 0xD4);
    mouse_wait(1); port_byte_out(0x60, a_write);
}

uint8_t mouse_read() {
    mouse_wait(0); return port_byte_in(0x60);
}

static void mouse_callback(registers_t regs) {
    uint8_t status = port_byte_in(0x64);
    if (!(status & 0x01)) return; 

    uint8_t data = port_byte_in(0x60);
    mouse_byte[mouse_cycle++] = data;

    if (mouse_cycle == 3) { 
        mouse_cycle = 0;
        uint8_t flags = mouse_byte[0];
        int8_t x_rel = mouse_byte[1];
        int8_t y_rel = mouse_byte[2];
        if ((flags & 0x80) || (flags & 0x40)) return;

        // 1. RESTORE BACKGROUND
        if (!first_run) {
            int idx = 0;
            for(int j=0; j<CURSOR_H; j++) {
                for(int i=0; i<CURSOR_W; i++) {
                    // Sadece cursor'ın çizildiği yerleri (0 olmayan) restore etsek daha hızlı olurdu
                    // Ama saved_bg'ye hepsini kaydettiysek geri yüklemek zorundayız.
                    // Veya sadece mouse_pointer'da şeffaf olmayan yerleri...
                    if (mouse_pointer[idx] != 0) {
                         // Ekran sınırlarını kontrol et
                         int px = prev_x + i;
                         int py = prev_y + j;
                         if (px < 640 && py < 480)
                             put_pixel(px, py, saved_bg[idx]);
                    }
                    idx++;
                }
            }
        }
        first_run = 0;

        // 2. MOVE
        mouse_state.x += x_rel;
        mouse_state.y -= y_rel; 
        if (mouse_state.x < 0) mouse_state.x = 0;
        if (mouse_state.x > 630) mouse_state.x = 630; // Kenarda kalsın diye
        if (mouse_state.y < 0) mouse_state.y = 0;
        if (mouse_state.y > 470) mouse_state.y = 470;

        mouse_state.left_button = (flags & 0x01);
        mouse_state.right_button = (flags & 0x02);
        
        prev_x = mouse_state.x;
        prev_y = mouse_state.y;

        // 3. SAVE BACKGROUND & DRAW CURSOR
        int idx = 0;
        for(int j=0; j<CURSOR_H; j++) {
            for(int i=0; i<CURSOR_W; i++) {
                int px = mouse_state.x + i;
                int py = mouse_state.y + j;
                
                // Şeffaf olmayan yerleri işle
                if (mouse_pointer[idx] != 0) {
                    if (px < 640 && py < 480) {
                        // Önce arkaplanı kaydet
                        saved_bg[idx] = get_pixel(px, py);
                        
                        // Sonra imleci çiz
                        int color = BLACK; // Varsayılan Sınır (1)
                        if (mouse_pointer[idx] == 2) color = WHITE; // İç (2)
                        
                        // Tıklama efekti (İçi Kırmızı olsun)
                        if (mouse_pointer[idx] == 2 && mouse_state.left_button) color = RED;
                        
                        put_pixel(px, py, color);
                    }
                }
                idx++;
            }
        }
    }
    (void)regs;
}

void mouse_reset_background() {
    first_run = 1;
}

void init_mouse() {
    uint8_t status;
    register_interrupt_handler(IRQ12, mouse_callback);
    mouse_wait(1); port_byte_out(0x64, 0xA8);
    mouse_wait(1); port_byte_out(0x64, 0x20); 
    mouse_wait(0); status = port_byte_in(0x60);
    status |= 0x02; status &= ~0x20; 
    mouse_wait(1); port_byte_out(0x64, 0x60); 
    mouse_wait(1); port_byte_out(0x60, status);
    mouse_write(0xF6); mouse_read(); 
    mouse_write(0xF4); mouse_read(); 
}
