#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arrayUtils.h"
#include "sorting.h"
#include "searching.h"
#include "comparator.h"
#include "timer.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <N> <K> <M>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int k = atoi(argv[2]);
    int m = atoi(argv[3]);

    srand(time(NULL));

    int *arr = malloc(n * sizeof(int));
    int *targets = malloc(k * sizeof(int));
    
    generateRandomArray(arr, n, m);
    generateRandomArray(targets, k, m);

    // а) Поиск K раз в неотсортированном массиве (линейный)
    clock_t start = clock();
    for (int i = 0; i < k; i++) {
        linearSearch(arr, n, targets[i]);
    }
    clock_t end = clock();
    printf("Linear search time: %f sec\n", getElapsedTime(start, end));

    // б) Сортировка (QuickSort)
    start = clock();
    quickSort(arr, n, sizeof(int), intComparator);
    end = clock();
    printf("QuickSort time: %f sec\n", getElapsedTime(start, end));

    // в) Поиск K раз в отсортированном массиве (бинарный)
    start = clock();
    for (int i = 0; i < k; i++) {
        binarySearch(arr, n, targets[i]);
    }
    end = clock();
    printf("Binary search time: %f sec\n", getElapsedTime(start, end));

    free(arr);
    free(targets);
    return 0;
}
