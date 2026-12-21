#include "trigram.h"
#include <stdio.h>
#include <stdlib.h>
#include <wctype.h>

static int sameTrigram(wchar_t a[4], wchar_t b[4]) {
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

static void addTrigram(TrigramStat *stat, wchar_t letters[4]) {
	for (int i = 0; i < stat->size; i++) {
		if (sameTrigram(stat->items[i].letters, letters)) {
			stat->items[i].count++;
			return;
		}
	}

	if (stat->size >= MAX_TRIGRAMS) {
		return;
	}

	Trigram *item = &stat->items[stat->size];
	item->letters[0] = letters[0];
	item->letters[1] = letters[1];
	item->letters[2] = letters[2];
	item->letters[3] = L'\0';
	item->count = 1;
	item->percent = 0.0;
	stat->size++;
}

void findTrigrams(wchar_t *text, int length, TrigramStat *stat) {
	for (int i = 0; i + 2 < length; i++) {
		if (iswalpha(text[i]) && iswalpha(text[i + 1])
		    && iswalpha(text[i + 2])) {
			wchar_t letters[4];
			letters[0] = towlower(text[i]);
			letters[1] = towlower(text[i + 1]);
			letters[2] = towlower(text[i + 2]);
			letters[3] = L'\0';
			addTrigram(stat, letters);
		}
	}
}

void computePercentages(TrigramStat *stat) {
	int total = 0;
	for (int i = 0; i < stat->size; i++) {
		total += stat->items[i].count;
	}
	stat->total = total;

	for (int i = 0; i < stat->size; i++) {
		if (total > 0) {
			stat->items[i].percent =
				(double)stat->items[i].count * 100.0 / (double)total;
		} else {
			stat->items[i].percent = 0.0;
		}
	}
}

static int compareByCountDesc(const void *a, const void *b) {
	Trigram *left = (Trigram *)a;
	Trigram *right = (Trigram *)b;
	return right->count - left->count;
}

void sortTrigrams(TrigramStat *stat) {
	if (stat->size > 1) {
		qsort(stat->items, (size_t)stat->size, sizeof(Trigram),
		      compareByCountDesc);
	}
}

void printTopTrigrams(TrigramStat *stat, int limit) {
	int toPrint = stat->size < limit ? stat->size : limit;

	for (int i = 0; i < toPrint; i++) {
		Trigram *item = &stat->items[i];
		fprintf(stdout, "%d) %ls %d %.0f%%\n",
		        i + 1, item->letters, item->count, item->percent);
	}
}