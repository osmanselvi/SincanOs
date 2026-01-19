#include "memory.h"
#include "utils.h"
#include "../drivers/screen.h"

/* Simple Heap Implementation */
#define HEAP_START 0x100000 // 1MB mark
#define HEAP_SIZE  0x100000 // 1MB Size

typedef struct mem_block {
    size_t size;
    int is_free;
    struct mem_block *next;
} mem_block_t;

mem_block_t *heap_head = (mem_block_t *)HEAP_START;

void init_dynamic_mem() {
    heap_head->size = HEAP_SIZE - sizeof(mem_block_t);
    heap_head->is_free = 1;
    heap_head->next = NULL;
}

void *kmalloc(size_t size) {
    mem_block_t *curr = heap_head;
    while (curr) {
        if (curr->is_free && curr->size >= size) {
            /* Split block if enough space */
            if (curr->size > size + sizeof(mem_block_t)) {
                mem_block_t *new_block = (mem_block_t *)((uint8_t *)curr + sizeof(mem_block_t) + size);
                new_block->size = curr->size - size - sizeof(mem_block_t);
                new_block->is_free = 1;
                new_block->next = curr->next;
                
                curr->size = size;
                curr->next = new_block;
            }
            curr->is_free = 0;
            return (void *)((uint8_t *)curr + sizeof(mem_block_t));
        }
        curr = curr->next;
    }
    kprint_color("Error: Out of Memory!\n", RED_ON_BLACK);
    return NULL;
}

void kfree(void *ptr) {
    if (!ptr) return;
    mem_block_t *block = (mem_block_t *)((uint8_t *)ptr - sizeof(mem_block_t));
    block->is_free = 1;
    
    /* Merge with next block if free (Simple coalescing) */
    if (block->next && block->next->is_free) {
        block->size += block->next->size + sizeof(mem_block_t);
        block->next = block->next->next;
    }
}
