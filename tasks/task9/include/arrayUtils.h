#ifndef ARRAY_UTILS_H
#define ARRAY_UTILS_H

#include <stdlib.h>

// Заполняет массив случайными числами от 0 до maxVal
void generateRandomArray(int *array, int size, int maxVal);

// Печатает массив (для отладки)
void printArray(const int *array, int size);

#endif
