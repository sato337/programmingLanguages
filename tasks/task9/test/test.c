#include <stdio.h>
#include "sorting.h"
#include "searching.h"
#include "comparator.h"

int main(void) {
    printf("Starting tests...\n");

    int arr[] = {5, 2, 9, 1, 5, 6};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Тест 1: Быстрая сортировка
    quickSort(arr, size, sizeof(int), intComparator);
    int expected[] = {1, 2, 5, 5, 6, 9};
    int sortPassed = 1;
    for (int i = 0; i < size; i++) {
        if (arr[i] != expected[i]) sortPassed = 0;
    }
    if (sortPassed) printf("[OK] QuickSort works\n");
    else printf("[FAIL] QuickSort is broken\n");

    // Тест 2: Бинарный поиск (ищем 6, она на индексе 4)
    if (binarySearch(arr, size, 6) == 4) {
        printf("[OK] BinarySearch works\n");
    } else {
        printf("[FAIL] BinarySearch is broken\n");
    }

    // Тест 3: Линейный поиск (ищем 9, она на индексе 5)
    if (linearSearch(arr, size, 9) == 5) {
        printf("[OK] LinearSearch works\n");
    } else {
        printf("[FAIL] LinearSearch is broken\n");
    }

    return 0;
}
