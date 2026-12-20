#include "task.h"
#include "palindrome.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

int solveTask(const char *filename) {
	char bytes[1024];

	FILE *file = fopen(filename, "rb");
	if (file == NULL) {
		fprintf(stderr, "Cannot open %s\n", filename);
		return 1;
	}
	size_t byteCount = fread(bytes, 1, sizeof(bytes) - 1, file);
	fclose(file);
	bytes[byteCount] = '\0';

	wchar_t wide[512];
	size_t wideCount = mbstowcs(wide, bytes, 511);
	if (wideCount == (size_t)-1) {
		fprintf(stderr, "Invalid UTF-8\n");
		return 1;
	}

	wchar_t normalized[512];
	int normCount = 0;
	for (size_t i = 0; i < wideCount; i++) {
		if (iswalpha(wide[i])) {
			normalized[normCount] = towlower(wide[i]);
			normCount++;
		}
	}

	int bestStart = 0;
	int bestLen = 0;
	findLongestPalindrome(normalized, normCount, &bestStart, &bestLen);

	for (int i = 0; i < bestLen; i++) {
		char utf8[8];
		int written = wctomb(utf8, normalized[bestStart + i]);
		if (written > 0) {
			fwrite(utf8, 1, (size_t)written, stdout);
		}
	}
	printf("\n");
	return 0;
}
