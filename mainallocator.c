#include <stdio.h>
#include "allocator.h"

extern BlockHeader* free_list_head;

int main(void) {
    init_allocator();
    printf(" Initial Heap \n");
    print_heap();

    printf(" We allocate p1 (100B), p2 (200B), p3 (300B) \n");
    void *p1 = my_malloc(100);
    void *p2 = my_malloc(200);
    void *p3 = my_malloc(300);
    print_heap();

    printf(" We free p2 (200B) \n");
    my_free(p2);
    print_heap(); 

    printf(" We free p1 (100B) -> Should merge with p2! \n");
    my_free(p1);
    print_heap(); 

    printf(" We free p3 (300B) -> All heap becomes one single block \n");
    my_free(p3);
    print_heap(); 

    return 0;
}