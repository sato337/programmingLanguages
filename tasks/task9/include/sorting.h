#ifndef SORTING_H
#define SORTING_H

#include "comparator.h"

void quickSort(int *array, int size, int (*comp)(int, int));

#endif
