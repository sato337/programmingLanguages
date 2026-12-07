#include "sorting.h"

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quickSort(int *array, int size, int (*comp)(int, int)) {
    if (size < 2) return;

    int pivot = array[size - 1];
    int i = 0;

    for (int j = 0; j < size - 1; j++) {
        if (comp(array[j], pivot) < 0) {
            swap(&array[i], &array[j]);
            i++;
        }
    }

    swap(&array[i], &array[size - 1]);

    // Рекурсивные вызовы для левой и правой частей
    quickSort(array, i, comp);
    quickSort(array + i + 1, size - i - 1, comp);
}