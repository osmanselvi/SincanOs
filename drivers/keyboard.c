#include "keyboard.h"
#include "../drivers/ports.h"
#include "../cpu/isr.h"
#include "../drivers/screen.h"
#include "../kernel/kernel.h"
#include "../kernel/utils.h" // append, backspace, strlen

#define BACKSPACE 0x0E
#define ENTER 0x1C

static char key_buffer[256];

#define SC_MAX 57
const char *sc_name[] = { "ERROR", "Esc", "1", "2", "3", "4", "5", "6", 
    "7", "8", "9", "0", "-", "=", "Backspace", "Tab", "Q", "W", "E", 
        "R", "T", "Y", "U", "I", "O", "P", "[", "]", "Enter", "Lctrl", 
        "A", "S", "D", "F", "G", "H", "J", "K", "L", ";", "'", "`", 
        "LShift", "\\", "Z", "X", "C", "V", "B", "N", "M", ",", ".", 
        "/", "RShift", "Keypad *", "LAlt", "Space" };

const char sc_ascii[] = { '?', '?', '1', '2', '3', '4', '5', '6',     
    '7', '8', '9', '0', '-', '=', '?', '?', 'q', 'w', 'e', 'r', 't', 'y', 
        'u', 'i', 'o', 'p', '[', ']', '?', '?', 'a', 's', 'd', 'f', 'g', 
        'h', 'j', 'k', 'l', ';', '\'', '`', '?', '\\', 'z', 'x', 'c', 'v', 
        'b', 'n', 'm', ',', '.', '/', '?', '?', '?', ' ' };

/* Oyunlar için son basılan tuşu tutar */
volatile char last_key = 0;
volatile uint8_t last_scancode = 0;
static int shift_pressed = 0; // Shift durumu
static int shell_mode = 1; // Varsayılan Shell Modu Açık

void set_shell_mode(int mode) {
    shell_mode = mode;
}

char get_last_key() { return last_key; }
uint8_t get_last_scancode() { return last_scancode; }

void reset_last_key() { last_key = 0; last_scancode = 0; }

static void keyboard_callback(registers_t regs) {
    /* PIC'ten scancode oku */
    uint8_t scancode = port_byte_in(0x60);
    
    /* Shift Basıldı mı? (Make Code) */
    if (scancode == 0x2A || scancode == 0x36) {
        shift_pressed = 1;
        return;
    }
    
    /* Shift Bırakıldı mı? (Break Code) */
    if (scancode == 0xAA || scancode == 0xB6) {
        shift_pressed = 0;
        return;
    }

    /* Tuş bırakma kodlarını (Release) yoksay (Shift hariç, onu yukarıda hallettik) */
    if (scancode & 0x80) {
        // Tuş bırakıldı
    } else {
        /* Tuşa basıldı (MAKE CODE) */
        last_scancode = scancode;
        
        if (scancode <= SC_MAX) {
             char letter = sc_ascii[(int)scancode];
             
             /* Shift Karakter Dönüşümü */
             if (shift_pressed) {
                 if (letter >= 'a' && letter <= 'z') {
                     letter -= 32; // Küçük -> Büyük
                 }
             }
             
             last_key = letter;
        }
    }

    /* EĞER SHELL MODU KAPALIYSA, BURADAN SONRASINI YAPMA (User Input yok) */
    if (!shell_mode) return;

    if (scancode == BACKSPACE) {
        if (strlen(key_buffer) > 0) {
            backspace(key_buffer);
            kprint_backspace();
        }
    } else if (scancode == ENTER) {
        kprint("\n");
        user_input(key_buffer); /* KERNEL CALLBACK */
        key_buffer[0] = '\0';
    } else {
        /* Shell için buffer'a ekle (Sadece görünebilir karakterler) */
         if (scancode <= SC_MAX) {
            char letter = sc_ascii[(int)scancode];
            
             /* Shift Karakter Dönüşümü (Tekrar) - Yukarıda yaptık ama burada buffer için lazım */
             if (shift_pressed) {
                 if (letter >= 'a' && letter <= 'z') {
                     letter -= 32;
                 }
             }

            // ? karakterlerini ve özel tuşları basmayalım
            if (letter != '?') {
                char str[2] = {letter, '\0'};
                append(key_buffer, letter);
                kprint(str);
            }
         }
    }
    (void)regs;
}

void init_keyboard() {
   register_interrupt_handler(33, keyboard_callback);
   key_buffer[0] = '\0';
}
