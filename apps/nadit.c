#include "nadit.h"
#include "../drivers/screen.h"
#include "../drivers/keyboard.h"
#include "../fs/fs.h"
#include "../kernel/utils.h"

#define MAX_CONTENT_SIZE 1024
char file_buffer[MAX_CONTENT_SIZE];
int cursor_pos = 0;
int buffer_len = 0;

void render_nadit_interface(char *filename, char *status_msg) {
    clear_screen();
    
    /* Üst Bar */
    kprint_at_color(" NADIT: ", 0, 0, WHITE_ON_BLACK); 
    kprint_color(filename, YELLOW_ON_BLACK);
    
    /* İçerik */
    kprint_at(file_buffer, 0, 2);
    
    /* İmleç */
    // Basit bir imleç (string sonuna konan '_')
    // Gerçek bir cursor yönetimi için satır/sütun hesabı gerekir.
    // Şimdilik sadece sona ekliyoruz.
    kprint("_");

    /* Alt Bar (Status) */
    kprint_at_color("--------------------------------------------------------------------------------", 0, 23, WHITE_ON_BLACK);
    kprint_at_color(" [TAB] Save    [ESC] Exit ", 0, 24, GREEN_ON_BLACK);
    
    if (status_msg[0] != '\0') {
         kprint_color(" | ", WHITE_ON_BLACK);
         kprint_color(status_msg, RED_ON_BLACK);
    }
}

void start_nadit(char *filename) {
    /* 1. Varsa dosyayı oku (Şimdilik boş) */
    
    file_buffer[0] = '\0';
    buffer_len = 0;
    cursor_pos = 0;
    
    char status[32] = "Ready";
    int running = 1;
    
    reset_last_key();
    
    /* Shell girişini devre dışı bırak (Enter sorununu çözer) */
    set_shell_mode(0);

    while(running) {
        render_nadit_interface(filename, status);
        
        // Input bekle
        while(get_last_scancode() == 0 && get_last_key() == 0); 
        
        char key = get_last_key();
        uint8_t scancode = get_last_scancode();
        
        reset_last_key(); // Tuşu aldık, sıfırla

        if (scancode == 1) { // ESC -> Exit
            running = 0;
        } 
        else if (scancode == 15) { // TAB -> Save
            /* Eğer dosya yoksa oluşturmayı dene (Basitçe write yapıyoruz) */
            fs_write_file(filename, file_buffer);
            strcpy(status, "SAVED!");
            
            /* Gecikme ile kullanıcı görsün */
            for(volatile int k=0; k<20000000; k++);
        }
        else if (key == '\b') { // Backspace
            if (buffer_len > 0) {
                file_buffer[buffer_len - 1] = '\0';
                buffer_len--;
            }
        }
        else if (scancode == 0x1C) { // ENTER
            if (buffer_len < MAX_CONTENT_SIZE - 2) {
                file_buffer[buffer_len] = '\n';
                file_buffer[buffer_len + 1] = '\0';
                buffer_len++;
            }
        }
        else if (key != 0) { // Normal Karakter
            if (buffer_len < MAX_CONTENT_SIZE - 2) {
                file_buffer[buffer_len] = key;
                file_buffer[buffer_len + 1] = '\0';
                buffer_len++;
            }
        }
        
        // Küçük bir gecikme (Debounce)
        for(volatile int k=0; k<1000000; k++);
    }
    
    /* Shell girişini tekrar aç */
    set_shell_mode(1);
    
    clear_screen();
    kprint("> ");
}
