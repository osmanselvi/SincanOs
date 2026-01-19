#include "snake.h"
#include "../drivers/screen.h"
#include "../drivers/keyboard.h"
#include "../drivers/timer.h"
#include "../kernel/utils.h"

// Basit Random
static unsigned long int next = 1;
int rand(void) {
    next = next * 1103515245 + 12345;
    return (unsigned int)(next/65536) % 32768;
}
void srand(unsigned int seed) {
    next = seed;
}

#define WIDTH 40
#define HEIGHT 20
#define OFFSET_X 10  // Biraz sola aldım, genişlik 80
#define OFFSET_Y 2

struct Point {
    int x, y;
};

void start_snake_game() {
    clear_screen();
    kprint_color("SNAKE GAME - Controls: WASD or Arrows. Exit: ENTER\n", GREEN_ON_BLACK);

    /* ÇERÇEVE ÇİZİMİ (Sadece Bir Kere) */
    for (int x = 0; x < WIDTH; x++) {
        kprint_at_color("#", x + OFFSET_X, OFFSET_Y - 1, RED_ON_BLACK);      // Üst
        kprint_at_color("#", x + OFFSET_X, OFFSET_Y + HEIGHT, RED_ON_BLACK); // Alt
    }
    for (int y = 0; y < HEIGHT; y++) {
        kprint_at_color("#", OFFSET_X - 1, y + OFFSET_Y, RED_ON_BLACK);      // Sol
        kprint_at_color("#", OFFSET_X + WIDTH, y + OFFSET_Y, RED_ON_BLACK);  // Sağ
    }

    struct Point snake[100];
    int snake_len = 3;
    snake[0].x = 12; snake[0].y = 10;
    snake[1].x = 11; snake[1].y = 10;
    snake[2].x = 10; snake[2].y = 10;

    struct Point food;
    srand(get_tick_count());
    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;

    int dir_x = 1; 
    int dir_y = 0; 
    int game_over = 0;
    int score = 0;

    // Yılanı İlk Kez Çiz
    for (int i = 0; i < snake_len; i++) {
        if(i==0) kprint_at_color("O", snake[i].x + OFFSET_X, snake[i].y + OFFSET_Y, GREEN_ON_BLACK);
        else kprint_at_color("o", snake[i].x + OFFSET_X, snake[i].y + OFFSET_Y, GREEN_ON_BLACK);
    }
    kprint_at_color("@", food.x + OFFSET_X, food.y + OFFSET_Y, RED_ON_BLACK);

    reset_last_key(); 

    while(!game_over) {
        // --- INPUT ---
        uint8_t code = get_last_scancode();
        char key = get_last_key();
        
        if (code == 0x48 && dir_y != 1) { dir_x = 0; dir_y = -1; }      // YUKARI
        else if (code == 0x50 && dir_y != -1) { dir_x = 0; dir_y = 1; } // AŞAĞI
        else if (code == 0x4B && dir_x != 1) { dir_x = -1; dir_y = 0; } // SOL
        else if (code == 0x4D && dir_x != -1) { dir_x = 1; dir_y = 0; } // SAĞ
        else if (code == 0x1C) { game_over = 1; }

        if ((key == 'W' || key == 'w') && dir_y != 1) { dir_x = 0; dir_y = -1; }
        else if ((key == 'S' || key == 's') && dir_y != -1) { dir_x = 0; dir_y = 1; }
        else if ((key == 'A' || key == 'a') && dir_x != 1) { dir_x = -1; dir_y = 0; }
        else if ((key == 'D' || key == 'd') && dir_x != -1) { dir_x = 1; dir_y = 0; }
        else if (key == 'Q' || key == 'q') { game_over = 1; }

        /* Kuyruğun en sonunu SİL (Yeni pozisyona geçmeden önce) */
        struct Point tail = snake[snake_len - 1];
        kprint_at_color(" ", tail.x + OFFSET_X, tail.y + OFFSET_Y, BLACK);

        /* Hareket */
        for (int i = snake_len - 1; i > 0; i--) {
            snake[i] = snake[i-1];
        }
        snake[0].x += dir_x;
        snake[0].y += dir_y;

        /* Duvar */
        if (snake[0].x < 0 || snake[0].x >= WIDTH || snake[0].y < 0 || snake[0].y >= HEIGHT) {
            game_over = 1;
        }
        /* Kendine Çarpma */
        for (int i = 1; i < snake_len; i++) {
            if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
                game_over = 1;
            }
        }

        /* Yemek */
        if (snake[0].x == food.x && snake[0].y == food.y) {
            score += 10;
            // Kuyruk uzayacak, silinen kuyruğu geri getir (veya sadece o an silme)
            // Basitçe: Uzuyorsa son parçayı tekrar çizelim, aslında silmemeliydik
            // Ama silip tekrar yazmak da ok.
            snake_len++;
            snake[snake_len-1] = tail; // Eski kuyruk pozisyonunu yeni parça yap
            
            food.x = rand() % WIDTH;
            food.y = rand() % HEIGHT;
            
            // Yeni yemeği çiz
            kprint_at_color("@", food.x + OFFSET_X, food.y + OFFSET_Y, RED_ON_BLACK);
        }

        // --- ÇİZİM (Sadece Baş ve Boyun) ---
        // Baş (Yeni pozisyon)
        kprint_at_color("O", snake[0].x + OFFSET_X, snake[0].y + OFFSET_Y, GREEN_ON_BLACK);
        // Boyun (Eski baş artık 'o' oldu)
        if (snake_len > 1)
             kprint_at_color("o", snake[1].x + OFFSET_X, snake[1].y + OFFSET_Y, GREEN_ON_BLACK);

        /* Skoru Yaz */
        char score_str[16];
        kprint_at_color("Score: ", 60, 1, YELLOW_ON_BLACK); // 60. sütün, 1. satır
        itoa(score, score_str);
        kprint(score_str);
        
        /* DEBUG CHAR (Gecici) */
        // kprint_at_color("KEY:", 60, 2, GREEN_ON_BLACK);
        // char debug_char[2] = {key, 0};
        // kprint(debug_char);

        // Bekle (Hız)
        // Grafik modu olduğu için bekleme süresini azalttım, çizim zaten vakit alıyor.
        for (volatile int k = 0; k < 5000000; k++); 
    }

    clear_screen();
    kprint_color("\n\n   GAME OVER!\n", RED_ON_BLACK);
    kprint("   Final Score: ");
    char end_score[16];
    itoa(score, end_score);
    kprint(end_score);
    kprint("\n\n   Press ENTER to exit...");
    
    reset_last_key();
    while(1) {
        if (get_last_scancode() == 0x1C) break; // ENTER
    }
    clear_screen();
    kprint("> ");
}
