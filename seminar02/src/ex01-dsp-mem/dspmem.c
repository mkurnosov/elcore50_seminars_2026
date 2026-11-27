#include <stdio.h>
#include <stdlib.h>

// Константы (.rodata)
const int ELEMS_MAX = 1000;

// Инициализированные переменные (.data)
int DynamicLimit = 300;
float Speed[ELEMS_MAX] = {99.0};

// Неинициализированные переменные (.bss)
int CurLimit;
float Force[ELEMS_MAX];

int main(int argc, char* argv[])
{
    // Автоматические объекты (stack)
    int v[32];

    // Статические переменные (.data)
    static int RefCounter = 1;

    // Динамическое выделение памяти в куче (heap)
    int *ptr = malloc(sizeof(int) * 100);
    if (ptr == NULL) {
        printf("malloc failed\n");
    }

    printf("DSP coreid: %d\n", get_core_id());

    printf("=== .text\n");
    printf("main:         %p\n", &main);
    printf("=== .rodata\n");
    printf("ELEMS:        %p\n", &ELEMS_MAX);
    printf("=== .data\n");
    printf("DynamicLimit: %p\n", &DynamicLimit);
    printf("Speed:        %p\n", &Speed[0]);
    printf("RefCounter:   %p\n", &RefCounter);
    printf("=== .bss\n");
    printf("CurLimit:     %p\n", &CurLimit);
    printf("Force:        %p\n", &Force[0]);
    printf("=== Stack\n");
    printf("v:            %p\n", &v[0]);
    printf("=== Heap\n");
    printf("ptr:          %p\n", ptr);
    printf("sbrk:         %p\n", sbrk(0));
    return 0;
}
