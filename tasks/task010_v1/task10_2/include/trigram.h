#ifndef TRIGRAM_H
#define TRIGRAM_H

#include <wchar.h>

#define MAX_TRIGRAMS 128

typedef struct {
	wchar_t letters[4];
	int count;
	double percent;
} Trigram;

typedef struct {
	Trigram items[MAX_TRIGRAMS];
	int size;
	int total;
} TrigramStat;

void findTrigrams(wchar_t *text, int length, TrigramStat *stat);
void computePercentages(TrigramStat *stat);
void sortTrigrams(TrigramStat *stat);
void printTopTrigrams(TrigramStat *stat, int limit);

#endif
