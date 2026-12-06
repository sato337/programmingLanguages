#ifndef COMPARATOR_H
#define COMPARATOR_H

/**
 * @brief Сравнивает два целых числа для qsort/quickSort.
 * @return -1 если a < b, 1 если a > b, 0 если равны.
 */
int intComparator(const void *a, const void *b);

#endif
