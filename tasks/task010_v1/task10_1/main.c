#include <locale.h>
#include <stdio.h>
#include "task.h"

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		return 1;
	}

	// Подключаем локали окружения
	setlocale(LC_ALL, "");

	return solveTask(argv[1]);
}
