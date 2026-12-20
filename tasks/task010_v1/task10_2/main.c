#include <locale.h>
#include <stdio.h>
#include "app.h"

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		return 1;
	}

	setlocale(LC_ALL, "");

	return processFile(argv[1]);
}
