#include <stdio.h>
#include <stdlib.h>

#include "genRandKey.h"

char *genRandKey(int size){
	const char fullAsciiCharset[] = 
		"abcdefghijklmnopqrstuvwxyz"
		"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
		"0123456789"
		"!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~ ";

	char *xorKey = malloc(size + 1);

	int i;
	for (i = 0; i < size; i++){
		int index = rand() % (sizeof(fullAsciiCharset) - 1);
		xorKey[i] = fullAsciiCharset[index];
	}
	xorKey[size] = '\0';
	return xorKey;

}
