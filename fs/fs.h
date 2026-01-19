#ifndef FS_H
#define FS_H

#include <stdint.h>

#define FS_MAX_NODES 100
#define FS_NAME_LEN 32
#define FS_FILE 1
#define FS_DIR 2

typedef struct {
    char name[FS_NAME_LEN];
    uint8_t type;    // FS_FILE or FS_DIR
    uint32_t size;   // Size of file (0 for dir)
    uint32_t parent_index; // Index of parent directory
    char content[512]; // Simple fixed size content for files (512 bytes)
} fs_node_t;

void fs_init();
int fs_create_file(char *name);
int fs_create_dir(char *name);
void fs_list();
void get_file_list_string(char *buffer); // Dosya listesini string'e yazar
void fs_get_content(char *name, char *buffer); // Dosya içeriğini buffera yazar
int fs_find_file(char *name);
void fs_write_file(char *name, char *text);
void fs_read_file(char *name);

#endif
