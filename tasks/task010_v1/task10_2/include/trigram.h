#ifndef TRIGRAM_H
#define TRIGRAM_H

#include <wchar.h>

typedef struct {
	wchar_t letters[3];
	int count;
	double percent;
} Trigram;

typedef struct {
	Trigram *items;
	int size;
	int capacity;
	int total;
} TrigramStat;

void findTrigrams(const wchar_t *text, int length, TrigramStat *stat);
void computePercentages(TrigramStat *stat);
void sortTrigrams(TrigramStat *stat);
void printTopTrigrams(const TrigramStat *stat, int limit);
void freeTrigramStat(TrigramStat *stat);

#endif
