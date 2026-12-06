#include <stdio.h>
#include "arrayUtils.h"

void generateRandomArray(int *array, int size, int maxVal) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % (maxVal + 1);
    }
}

void printArray(const int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}
