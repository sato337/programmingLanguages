#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "xorFile.h"

void xorFile(const char *filename, const char *key) {
	int key_len = strlen(key);
	if (key_len == 0) {
		printf("Error: Key cannot be empty!\n");
		return;
	}

	FILE *fp = fopen(filename, "rb");
	if (fp == NULL) {
		perror("Error opening file");
		return;
	}

	fseek(fp, 0, SEEK_END);
	long file_size = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	if (file_size == 0) {
		printf("Error: File is empty!\n");
		fclose(fp);
		return;
	}

	unsigned char *buffer = malloc(file_size);
		if (buffer == NULL) {
		printf("Memory allocation failed!\n");
		fclose(fp);
		return;
	}

	fread(buffer, 1, file_size, fp);
	fclose(fp);

	for (long i = 0; i < file_size; i++) {
		buffer[i] = buffer[i] ^ key[i % key_len];
	}

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		perror("Error opening file for writing");
		free(buffer);
		return;
	}

	fwrite(buffer, 1, file_size, fp);

	fclose(fp);    
	free(buffer);

	printf("Success: '%s' encrypted/decrypted,\n", filename);
}
