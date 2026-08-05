#include "allocator.h"
#include <stdio.h>
#include <string.h>

#define POOL_SIZE (1024 * 1024)
#define ALIGN8(s) (((s) + 7) & ~7)

static unsigned char memory_pool[POOL_SIZE];
BlockHeader *free_list_head = NULL;

void init_allocator(void) {
    free_list_head = (BlockHeader *)memory_pool;
    free_list_head->size = POOL_SIZE - sizeof(BlockHeader);
    free_list_head->is_free = 1;
    free_list_head->next = NULL;
}

void *my_malloc(size_t size) {
    if (size == 0) {
        return NULL;
    }

    size = ALIGN8(size);

    BlockHeader *current = free_list_head;

    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            if (current->size >= size + sizeof(BlockHeader) + 8) {
                BlockHeader *new_block = (BlockHeader *)((char *)(current + 1) + size);

                new_block->size = current->size - size - sizeof(BlockHeader);
                new_block->is_free = 1;
                new_block->next = current->next;

                current->size = size;
                current->next = new_block;
            }
            current->is_free = 0;
            return (void *)(current + 1);
        }
        current = current->next;
    }

    return NULL;
}

static void coalesce(void) {
    BlockHeader *current = free_list_head;

    while (current != NULL && current->next != NULL) {
        if (current->is_free && current->next->is_free) {
            current->size += sizeof(BlockHeader) + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
}

void my_free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    BlockHeader *header = (BlockHeader *)ptr - 1;
    header->is_free = 1;

    coalesce();
}

void *my_calloc(size_t num, size_t size) {
    size_t total_size = num * size;

    if (num != 0 && total_size / num != size) {
        return NULL;
    }

    void *ptr = my_malloc(total_size);
    if (ptr != NULL) {
        memset(ptr, 0, total_size);
    }
    return ptr;
}

void *my_realloc(void *ptr, size_t new_size) {
    if (ptr == NULL) {
        return my_malloc(new_size);
    }

    if (new_size == 0) {
        my_free(ptr);
        return NULL;
    }

    BlockHeader *header = (BlockHeader *)ptr - 1;
    new_size = ALIGN8(new_size);

    if (header->size >= new_size) {
        return ptr;
    }

    void *new_ptr = my_malloc(new_size);
    if (new_ptr != NULL) {
        memcpy(new_ptr, ptr, header->size);
        my_free(ptr); 
    }

    return new_ptr;
}

void print_heap(void) {
    printf("\n=== HEAP STATUS ===\n");
    BlockHeader *current = free_list_head;
    int index = 0;

    while (current != NULL) {
        printf("Block %2d | Address: %p | Size: %6zuB | Status: %s\n",
               index++,
               (void *)current,
               current->size,
               current->is_free ? "FREE " : "ALLOCATED");
        current = current->next;
    }
    printf("==================\n\n");
}