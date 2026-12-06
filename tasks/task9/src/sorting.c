#include <string.h>
#include "sorting.h"

// Обмен двух элементов местами (универсальный)
static void swap(void *a, void *b, size_t size) {
    char temp[size];
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

// Рекурсивная реализация быстрой сортировки (Схема Ломуто)
static void quickSortRecursive(char *base, size_t num, size_t size, 
                               int (*comp)(const void *, const void *)) {
    if (num < 2) return;

    // Копируем опорный элемент (последний) в буфер, 
    // чтобы свопы не изменили его значение
    char pivot[size];
    memcpy(pivot, base + (num - 1) * size, size);

    size_t i = 0;
    for (size_t j = 0; j < num - 1; j++) {
        // Если текущий элемент меньше опорного, меняем его местами с i
        if (comp(base + j * size, pivot) < 0) {
            swap(base + i * size, base + j * size, size);
            i++;
        }
    }
    
    // Ставим опорный элемент на его законное место (между меньшими и большими)
    swap(base + i * size, base + (num - 1) * size, size);

    // Рекурсивные вызовы для левой и правой частей
    quickSortRecursive(base, i, size, comp);
    quickSortRecursive(base + (i + 1) * size, num - i - 1, size, comp);
}

void quickSort(void *base, size_t num, size_t size, 
               int (*comp)(const void *, const void *)) {
    quickSortRecursive((char *)base, num, size, comp);
}
