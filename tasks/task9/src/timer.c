#include "timer.h"

// Делит тики на количество тиков в одной секунде
double getElapsedTime(clock_t start, clock_t end) {
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}
