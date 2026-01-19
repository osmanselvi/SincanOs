#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include <stddef.h>

void init_dynamic_mem();
void *kmalloc(size_t size);
void kfree(void *ptr);

#endif
