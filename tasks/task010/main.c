#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include "palindrome.h"
#include "trigram.h"

#define MAX_SIZE (10 * 1024 * 1024)

/* Читает файл и конвертирует в wide-строку */
static wchar_t *readFile(const char *name)
{
    FILE *f = fopen(name, "r");
    if (!f) { perror("fopen"); return NULL; }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (size <= 0 || size > MAX_SIZE) {
        fclose(f); return NULL;
    }

    char *raw = malloc(size + 1);
    if (!raw) { fclose(f); return NULL; }

    fread(raw, 1, size, f);
    raw[size] = '\0';
    fclose(f);

    size_t wlen = mbstowcs(NULL, raw, 0);
    if (wlen == (size_t)-1) { free(raw); return NULL; }

    wchar_t *wide = malloc((wlen + 1) * sizeof(wchar_t));
    if (!wide) { free(raw); return NULL; }

    mbstowcs(wide, raw, wlen + 1);
    free(raw);
    return wide;
}

static void printUsage(const char *prog)
{
    fprintf(stderr, "Использование: %s <файл>\n", prog);
}

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");

    if (argc != 2) {
        printUsage(argv[0]);
        return 1;
    }

    wchar_t *text = readFile(argv[1]);
    if (!text) return 1;

    /* Задача 1: палиндром */
    wchar_t pal[1024];
    int len = findLongestPalindrome(text, pal, 1024);
    wprintf(L"=== Палиндром ===\n");
    if (len > 0)
        wprintf(L"Длина: %d\n\"%ls\"\n\n", len, pal);
    else
        wprintf(L"Не найден\n\n");

    /* Задача 2: триграммы */
    TrigramStat stat;
    collectTrigrams(text, &stat);
    wprintf(L"=== Топ-10 триграмм ===\n");
    wprintf(L"Всего: %d, уникальных: %d\n\n",
            stat.total, stat.unique);
    printTrigramStat(&stat);

    free(text);
    return 0;
}
