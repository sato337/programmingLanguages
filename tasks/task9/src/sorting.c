#include "sorting.h"

// Простой обмен двух чисел
static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Рекурсивная быстрая сортировка (Схема Ломуто)
static void quickSortRecursive(int *array, int size, int (*comp)(int, int)) {
    if (size < 2) return;

    // Опорный элемент — последний
    int pivot = array[size - 1];
    int i = 0;

    for (int j = 0; j < size - 1; j++) {
        // Если текущий элемент меньше опорного
        if (comp(array[j], pivot) < 0) {
            swap(&array[i], &array[j]);
            i++;
        }
    }
    
    // Ставим опорный элемент на его место
    swap(&array[i], &array[size - 1]);

    // Рекурсивные вызовы для левой и правой частей
    quickSortRecursive(array, i, comp);
    quickSortRecursive(array + i + 1, size - i - 1, comp);
}

// Обертка (точка входа)
void quickSort(int *array, int size, int (*comp)(int, int)) {
    quickSortRecursive(array, size, comp);
}