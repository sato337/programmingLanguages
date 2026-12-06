#include "comparator.h"

int intComparator(const void *a, const void *b) {
    int intA = *(const int *)a;
    int intB = *(const int *)b;
    if (intA < intB) return -1;
    if (intA > intB) return 1;
    return 0;
}
