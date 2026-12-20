#ifndef TRIGRAM_H
#define TRIGRAM_H

#include <wchar.h>

#define TOP_N 10

typedef struct Trigram {
    wchar_t tri[4];
    int     count;
    double  percent;
} Trigram;

typedef struct TrigramStat {
    Trigram top[TOP_N];
    int     total;
    int     unique;
} TrigramStat;

void collectTrigrams(const wchar_t *text, TrigramStat *stat);
void printTrigramStat(const TrigramStat *stat);

#endif
