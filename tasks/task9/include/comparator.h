#ifndef COMPARATOR_H
#define COMPARATOR_H

/* Сравнивает два целых числа для qsort/quickSort.
  Возвращает -1 если a < b, 1 если a > b, 0 если равны.
*/
int intComparator(const void *a, const void *b);

#endif
