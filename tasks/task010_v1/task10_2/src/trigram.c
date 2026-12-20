#include "trigram.h"
#include <stdio.h>
#include <stdlib.h>
#include <wctype.h>

static int sameTrigram(const wchar_t a[3], const wchar_t b[3]) {
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

static void growIfNeeded(TrigramStat *stat) {
	if (stat->size < stat->capacity) {
		return;
	}

	int newCapacity = stat->capacity == 0 ? 16 : stat->capacity * 2;
	Trigram *newItems = realloc(stat->items,
	                            sizeof(Trigram) * (size_t)newCapacity);
	if (newItems == NULL) {
		return;
	}

	stat->items = newItems;
	stat->capacity = newCapacity;
}

static void addTrigram(TrigramStat *stat, const wchar_t letters[3]) {
	for (int i = 0; i < stat->size; i++) {
		if (sameTrigram(stat->items[i].letters, letters)) {
			stat->items[i].count++;
			return;
		}
	}

	growIfNeeded(stat);
	if (stat->size >= stat->capacity) {
		return;
	}

	Trigram *item = &stat->items[stat->size];
	item->letters[0] = letters[0];
	item->letters[1] = letters[1];
	item->letters[2] = letters[2];
	item->count = 1;
	item->percent = 0.0;
	stat->size++;
}

void findTrigrams(const wchar_t *text, int length, TrigramStat *stat) {
	for (int i = 0; i + 2 < length; i++) {
		if (iswalpha(text[i]) && iswalpha(text[i + 1])
		    && iswalpha(text[i + 2])) {
			wchar_t letters[3];
			letters[0] = towlower(text[i]);
			letters[1] = towlower(text[i + 1]);
			letters[2] = towlower(text[i + 2]);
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
	const Trigram *left = (const Trigram *)a;
	const Trigram *right = (const Trigram *)b;
	return right->count - left->count;
}

void sortTrigrams(TrigramStat *stat) {
	if (stat->size > 1) {
		qsort(stat->items, (size_t)stat->size, sizeof(Trigram),
		      compareByCountDesc);
	}
}

void printTopTrigrams(const TrigramStat *stat, int limit) {
	int toPrint = stat->size < limit ? stat->size : limit;
	char utf8[8];

	for (int i = 0; i < toPrint; i++) {
		const Trigram *item = &stat->items[i];
		printf("%d) ", i + 1);
		for (int j = 0; j < 3; j++) {
			int written = wctomb(utf8, item->letters[j]);
			if (written > 0) {
				fwrite(utf8, 1, (size_t)written, stdout);
			}
		}
		printf(" %d %.0f%%\n", item->count, item->percent);
	}
}

void freeTrigramStat(TrigramStat *stat) {
	free(stat->items);
	stat->items = NULL;
	stat->size = 0;
	stat->capacity = 0;
	stat->total = 0;
}

