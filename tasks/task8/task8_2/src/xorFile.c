#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "xorFile.h"

void xorFile(const char *filename, const char *key) {
	int key_len = strlen(key);

	FILE *fp = fopen(filename, "rb");
	if (fp == NULL) {
		perror("Error opening file");
		return;
	}

	fseek(fp, 0, SEEK_END);
	long  file_size = ftell(fp);
	fseek(fp, 0, SEEK_SET);


	unsigned char *buffer = malloc(file_size);

	fread(buffer, 1, file_size, fp);
	fclose(fp);
	
	// Побайтовое XOR-шифрование; (i % key_len) зацикливает ключ по кругу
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
