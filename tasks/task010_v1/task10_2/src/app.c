#include "app.h"
#include "trigram.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

static char *readAllFile(char *filename, int *outSize) {
	FILE *file = fopen(filename, "rb");
	if (file == NULL) {
		return NULL;
	}

	fseek(file, 0, SEEK_END);
	long size = ftell(file);
	fseek(file, 0, SEEK_SET);
	if (size < 0) {
		fclose(file);
		return NULL;
	}

	char *buffer = malloc((size_t)size + 1);
	if (buffer == NULL) {
		fclose(file);
		return NULL;
	}

	size_t readCount = fread(buffer, 1, (size_t)size, file);
	fclose(file);
	buffer[readCount] = '\0';
	*outSize = (int)readCount;
	return buffer;
}

int processFile(char *filename) {
	int byteCount = 0;
	char *bytes = readAllFile(filename, &byteCount);
	if (bytes == NULL) {
		fprintf(stderr, "Cannot open %s\n", filename);
		return 1;
	}

	wchar_t wide[512];
	size_t wideCount = mbstowcs(wide, bytes, 511);
	free(bytes);
	if (wideCount == (size_t)-1) {
		fprintf(stderr, "Invalid UTF-8\n");
		return 1;
	}

	TrigramStat stat = {0};
	findTrigrams(wide, (int)wideCount, &stat);
	computePercentages(&stat);
	sortTrigrams(&stat);
	printTopTrigrams(&stat, 10);

	return 0;
}