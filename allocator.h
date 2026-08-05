#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

typedef struct BlockHeader {
    size_t size;
    int is_free;
    struct BlockHeader* next;
} BlockHeader;

void init_allocator(void);
void* my_malloc(size_t size);
void my_free(void* ptr);
void print_heap(void);
void *my_calloc(size_t num, size_t size);
void *my_realloc(void *ptr, size_t new_size);

#endif