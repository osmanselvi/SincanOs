#include "kernel.h"
#include "../drivers/screen.h"
#include "../cpu/isr.h"
#include "../drivers/keyboard.h"
#include "../kernel/utils.h"
#include "../fs/fs.h"
#include "../drivers/ports.h"
#include "memory.h"
#include "../drivers/timer.h"
#include "rtc.h"
#include "../apps/snake.h"
#include "../apps/nadit.h"
#include "../drivers/vga.h"
#include "../apps/pong.h"
#include "../drivers/mouse.h"
#include "../gui/window.h" // GUI Header

volatile int run_snake = 0;
volatile int run_nadit = 0;
volatile int run_pong = 0;
volatile int run_gui = 0; // YENİ: GUI Modu
volatile int return_to_gui = 0;
char nadit_filename[32];

void print_prompt() {
    kprint_color("sincan", GREEN_ON_BLACK);
    kprint_color("@OS", YELLOW_ON_BLACK);
    kprint(" > ");
}

void kernel_main() {
    // 1. Önce Grafik Modunu Başlat (Mode 13h)
    vga_init();
    
    // Ekranı temizle (Siyah)
    vga_clear_screen(BLACK);

    // Kprint artık grafiksel çalışıyor
    kprint_at("SincanOs v1.1 (Grafik Terminal)", 0, 0);
    kprint("\n----------------------------------------\n");
    
    isr_install();
    irq_install();
    
    init_timer(50); 
    init_dynamic_mem(); 
    fs_init(); 

    kprint("\nSincanOs hazir! Dosya Sistemi: RAM.\n");
    kprint("Komutlar: HELP, LS, TOUCH, WRITE, PONG\n");
    
    init_keyboard();
    init_mouse();
    __asm__("sti");

    kprint("\n");
    print_prompt();

    while(1) {
        if (run_snake) {
            run_snake = 0;
            set_shell_mode(0);
            start_snake_game(); 
            if (return_to_gui) {
                return_to_gui = 0;
                run_gui = 1; // GUI'ye geri dön
            } else {
                set_shell_mode(1);
                clear_screen(); 
                print_prompt();
            }
        }
        if (run_nadit) {
            run_nadit = 0;
            start_nadit(nadit_filename);
            clear_screen(); 
            print_prompt();
        }
        if (run_pong) {
            run_pong = 0;
            set_shell_mode(0);
            start_pong_game(); 
            if (return_to_gui) {
                return_to_gui = 0;
                run_gui = 1; 
            } else {
                set_shell_mode(1);
                clear_screen(); 
                print_prompt();
            }
        }
        if (run_gui) {
            run_gui = 0;
            set_shell_mode(0); // Shell girdisini kapat
            
            // GUI Başlat
            init_gui();
            vga_clear_screen(3); // Cyan Masaüstü
            
            // Örnek Pencereler
            create_window("Dosya Yoneticisi", 50, 50, 300, 200);
            create_window("Saat", 400, 50, 150, 100);
            create_window("Not Defteri", 100, 300, 200, 150);
            
            // Örnek İkonlar
            create_icon("Pong Oyunu", "PONG", 20, 400);
            create_icon("Yilan Oyunu", "SNAKE", 80, 400);

            draw_windows(); // İlk çizim
            
            // GUI Döngüsü
            int gui_running = 1;
            while(gui_running) {
                if (gui_update() == 0) gui_running = 0; // İkona tıklanınca çık
                
                // ESC ile Çıkış
                
                // ESC ile Çıkış
                if (get_last_scancode() == 1) gui_running = 0;
                
                // Ufak gecikme (CPU yanmasın)
                for(volatile int k=0; k<10000; k++);
            }

            set_shell_mode(1);
            vga_clear_screen(BLACK); // Siyah Terminale Dön
            print_prompt();
        }
        __asm__("hlt");
    }
}

void user_input(char *input) {
    char command[32];
    char arg1[32];
    char arg2[128]; 
    int i = 0;
    int j = 0;

    /* Parsing */
    while(input[i] != ' ' && input[i] != '\0') {
        command[i] = input[i];
        i++;
    }
    command[i] = '\0';
    to_upper(command);

    if (input[i] == ' ') {
        i++; j = 0;
        while(input[i] != ' ' && input[i] != '\0') {
             arg1[j] = input[i]; i++; j++;
        }
        arg1[j] = '\0';
    } else arg1[0] = '\0';

    if (input[i] == ' ') {
        i++; j = 0;
        while(input[i] != '\0') {
             arg2[j] = input[i]; i++; j++;
        }
        arg2[j] = '\0';
    } else arg2[0] = '\0';


    if (strcmp(command, "EXIT") == 0) {
        kprint("Gule gule!\n");
        port_word_out(0xf4, 0x2000);
        asm volatile("hlt");
    } else if (strcmp(command, "WIN") == 0) {
        run_gui = 1;
    } else if (strcmp(command, "CLEAR") == 0) {
        clear_screen();
        print_prompt();
    } else if (strcmp(command, "LS") == 0) {
        fs_list();
        print_prompt();
    } else if (strcmp(command, "TOUCH") == 0) {
        if (strlen(arg1) > 0) fs_create_file(arg1);
        else kprint_color("Usage: TOUCH <name>\n", YELLOW_ON_BLACK);
        print_prompt();
    } else if (strcmp(command, "MKDIR") == 0) {
        if (strlen(arg1) > 0) fs_create_dir(arg1);
        else kprint_color("Usage: MKDIR <name>\n", YELLOW_ON_BLACK);
        print_prompt();
    } else if (strcmp(command, "READ") == 0) {
        if (strlen(arg1) > 0) fs_read_file(arg1);
        else kprint_color("Usage: READ <name>\n", YELLOW_ON_BLACK);
        print_prompt();
    } else if (strcmp(command, "WRITE") == 0) {
        if (strlen(arg1) > 0 && strlen(arg2) > 0) fs_write_file(arg1, arg2);
        else kprint_color("Usage: WRITE <file> <txt>\n", YELLOW_ON_BLACK);
        print_prompt();
    } else if (strcmp(command, "TIME") == 0) {
        print_time();
        print_prompt();
    } else if (strcmp(command, "SNAKE") == 0) {
        run_snake = 1; 
    } else if (strcmp(command, "NADIT") == 0) {
        if (strlen(arg1) > 0) {
            strcpy(nadit_filename, arg1);
            run_nadit = 1;
        } else {
             kprint_color("Usage: NADIT <file>\n", YELLOW_ON_BLACK);
             print_prompt();
        }
    } else if (strcmp(command, "VGA") == 0) {
        // VGA Test Modu
        vga_clear_screen(BLUE);
        draw_rect(100, 50, 120, 100, WHITE);
        vga_draw_string("Grafik Modu Aktif", 90, 90, WHITE, BLUE);
        // Çıkış yok, restart gerekli.
        while(1); 
    } else if (strcmp(command, "PONG") == 0) {
        run_pong = 1;
    } else if (strcmp(command, "MALLOC") == 0) {
         // ... Memory Test ...
        print_prompt();
    } else if (strcmp(command, "HELP") == 0) {
        kprint("SincanOs (Grafik Terminal)\n");
        kprint("PONG, SNAKE, NADIT, LS, CLEAR\n");
        kprint("WIN            - Pencere Yoneticisi\n");
        print_prompt();
    } else {
        kprint_color("Hata: ", RED_ON_BLACK);
        kprint(command);
        kprint("\n");
        print_prompt();
    }
}
