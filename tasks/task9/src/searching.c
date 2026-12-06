#include "searching.h"

int linearSearch(const int *array, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (array[i] == target) return i;
    }
    return -1;
}

int binarySearch(const int *array, int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (array[mid] == target) return mid;
        if (array[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
