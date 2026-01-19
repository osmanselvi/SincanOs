#include "pong.h"
#include "../drivers/vga.h"
#include "../drivers/keyboard.h"
#include "../kernel/utils.h"

#define PADDLE_WIDTH 4
#define PADDLE_HEIGHT 25
#define BALL_SIZE 4
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200

#define BG_COLOR BLUE
#define FG_COLOR WHITE
#define BALL_COLOR YELLOW

void draw_score(int score1, int score2) {
    char s1[10];
    char s2[10];
    itoa(score1, s1);
    itoa(score2, s2);
    vga_draw_string(s1, 100, 10, FG_COLOR, BG_COLOR);
    vga_draw_string("-", 160, 10, FG_COLOR, BG_COLOR);
    vga_draw_string(s2, 210, 10, FG_COLOR, BG_COLOR);
}

void start_pong_game() {
    vga_init();
    vga_clear_screen(BG_COLOR);
    
    int p1_y = 80;
    int p2_y = 80;
    int ball_x = 160;
    int ball_y = 100;
    int ball_dir_x = 2;
    int ball_dir_y = 2;
    int score1 = 0;
    int score2 = 0;
    int running = 1;
    
    // Top Hızı Kontrolü için Sayaç
    int ball_speed_counter = 0;
    int ball_speed_limit = 2; // Bu değeri artırırsanız top daha da yavaşlar

    reset_last_key();

    while(running) {
        // --- ÇİZİM FAZI (Eskileri Sil) ---
        draw_rect(10, p1_y, PADDLE_WIDTH, PADDLE_HEIGHT, BG_COLOR); 
        draw_rect(305, p2_y, PADDLE_WIDTH, PADDLE_HEIGHT, BG_COLOR); 
        draw_rect(ball_x, ball_y, BALL_SIZE, BALL_SIZE, BG_COLOR); 

        // --- GİRİŞ FAZI (Her döngüde kontrol edilir - Hızlı Tepki) ---
        char key = get_last_key();
        uint8_t scan = get_last_scancode();

        // Büyük/Küçük harf desteği eklendi
        if ((key == 'w' || key == 'W') && p1_y > 0) p1_y -= 5;
        if ((key == 's' || key == 'S') && p1_y < SCREEN_HEIGHT - PADDLE_HEIGHT) p1_y += 5;
        
        if ((key == 'o' || key == 'O') && p2_y > 0) p2_y -= 5;
        if ((key == 'l' || key == 'L') && p2_y < SCREEN_HEIGHT - PADDLE_HEIGHT) p2_y += 5;
        
        if (scan == 1) running = 0; // ESC
        reset_last_key();

        // --- TOP HAREKET FAZI (Sadece sayaç dolunca çalışır - Yavaş Hareket) ---
        ball_speed_counter++;
        if (ball_speed_counter > ball_speed_limit) {
            ball_speed_counter = 0;
            
            ball_x += ball_dir_x;
            ball_y += ball_dir_y;
            
            // Duvar
            if (ball_y <= 0 || ball_y >= SCREEN_HEIGHT - BALL_SIZE) ball_dir_y = -ball_dir_y;
            
            // Raket Çarpışmaları (Geliştirilmiş Açı Yok, Basit Sekme)
            if (ball_x <= 10 + PADDLE_WIDTH && ball_x >= 10 && 
                ball_y + BALL_SIZE >= p1_y && ball_y <= p1_y + PADDLE_HEIGHT) {
                ball_dir_x = -ball_dir_x;
                ball_x = 10 + PADDLE_WIDTH + 1;
            }
            if (ball_x + BALL_SIZE >= 305 && ball_x + BALL_SIZE <= 305 + PADDLE_WIDTH &&
                ball_y + BALL_SIZE >= p2_y && ball_y <= p2_y + PADDLE_HEIGHT) {
                ball_dir_x = -ball_dir_x;
                ball_x = 305 - BALL_SIZE - 1;
            }
            
            // Gol
            if (ball_x < 0) {
                score2++;
                ball_x = 160; ball_y = 100; ball_dir_x = 2;
                vga_clear_screen(BG_COLOR); // Gol olunca temizle
            }
            if (ball_x > SCREEN_WIDTH) {
                score1++;
                ball_x = 160; ball_y = 100; ball_dir_x = -2;
                vga_clear_screen(BG_COLOR);
            }
        }

        // --- ÇİZİM FAZI (Yenileri çiz) ---
        draw_rect(10, p1_y, PADDLE_WIDTH, PADDLE_HEIGHT, FG_COLOR);
        draw_rect(305, p2_y, PADDLE_WIDTH, PADDLE_HEIGHT, FG_COLOR);
        draw_rect(ball_x, ball_y, BALL_SIZE, BALL_SIZE, BALL_COLOR);
        draw_score(score1, score2);

        // --- GECİKME (Daha Az Bekleme) ---
        for(volatile int k=0; k<2000000; k++); 
    }
    
    // vga_exit yok
}
