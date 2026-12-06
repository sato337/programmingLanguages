#ifndef SORTING_H
#define SORTING_H

#include <stddef.h>
#include "comparator.h"

// Универсальная быстрая сортировка (аналог qsort)
void quickSort(void *base, size_t num, size_t size, 
               int (*comp)(const void *, const void *));

#endif
