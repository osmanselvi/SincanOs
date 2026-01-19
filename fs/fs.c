#include "fs.h"
#include "../kernel/utils.h"
#include "../drivers/screen.h"

// Basit Dosya Sistemi (FAT benzeri ama çok basit bağlı liste/array)
// Şimdilik sabit bir array kullanacağız.

#define MAX_FILES 32
#define FILE_NAME_LEN 32
#define FILE_CONTENT_LEN 1024

typedef struct {
    char name[FILE_NAME_LEN];
    char content[FILE_CONTENT_LEN]; // Static buffer, no malloc yet
    int size;
    int is_dir;
    int used;
} FileEntry;

FileEntry files[MAX_FILES];

void fs_init() {
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].used = 0;
    }
    // Örnek Dosyalar
    fs_create_file("readme.txt");
    fs_write_file("readme.txt", "SincanOs v1.0\nHazirlayan: DeepSeek AI\nGrafik Mod Test.");
    
    fs_create_file("notlar.txt");
    fs_write_file("notlar.txt", "Yapilacaklar:\n- GUI Gelistir\n- Dosya Sistemi\n- Network?");
    
    fs_create_file("test.txt");
    fs_write_file("test.txt", "Bu bir test dosyasidir.");
}

int fs_create_file(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!files[i].used) {
            strcpy(files[i].name, name);
            files[i].used = 1;
            files[i].is_dir = 0;
            files[i].size = 0;
            files[i].content[0] = '\0';
            return 1; // Başarılı
        }
    }
    return 0; // Yer yok
}

int fs_create_dir(char *name) {
    // Şimdilik fark yok
    return fs_create_file(name);
}

void fs_list() {
    kprint("Dosyalar:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            kprint("- ");
            kprint(files[i].name);
            kprint("\n");
        }
    }
}

// GUI için String Listesi
void get_file_list_string(char *buffer) {
    buffer[0] = '\0'; // Boşalt
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            strcat(buffer, files[i].name);
            strcat(buffer, "\n");
        }
    }
}

int fs_find_file(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used && strcmp(files[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void fs_write_file(char *name, char *text) {
    int id = fs_find_file(name);
    if (id != -1) {
        strcpy(files[id].content, text);
        files[id].size = strlen(text);
    } else {
        kprint("Hata: Dosya bulunamadi.\n");
    }
}

void fs_read_file(char *name) {
    int id = fs_find_file(name);
    if (id != -1) {
        kprint("--- "); kprint(name); kprint(" ---\n");
        kprint(files[id].content);
        kprint("\n--- EOF ---\n");
    } else {
        kprint("Hata: Dosya bulunamadi.\n");
    }
}

// GUI için İçerik Okuma
void fs_get_content(char *name, char *buffer) {
     int id = fs_find_file(name);
    if (id != -1) {
        strcpy(buffer, files[id].content);
    } else {
        buffer[0] = '\0';
    }
}
