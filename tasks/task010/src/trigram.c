#include <wchar.h>
#include <wctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "trigram.h"

#define MAX_TRI 100000

void collectTrigrams(const wchar_t *text, TrigramStat *stat)
{
    Trigram *arr;
    wchar_t *clean;
    int n, m, i, j, count, total, topN;

    memset(stat, 0, sizeof(TrigramStat));
    n = (int)wcslen(text);
    if (n < 3) return;

    /* 1) Чистим текст: только буквы, нижний регистр */
    clean = malloc(((size_t)n + 1) * sizeof(wchar_t));
    if (!clean) return;

    m = 0;
    for (i = 0; i < n; i++) {
        if (iswalpha((wint_t)text[i]))
            clean[m++] = towlower((wint_t)text[i]);
    }
    clean[m] = L'\0';

    if (m < 3) { free(clean); return; }

    /* 2) Считаем триграммы по clean */
    arr = calloc(MAX_TRI, sizeof(Trigram));
    if (!arr) { free(clean); return; }
    count = 0;

    for (i = 0; i <= m - 3; i++) {
        wchar_t tri[4];
        tri[0] = clean[i];
        tri[1] = clean[i + 1];
        tri[2] = clean[i + 2];
        tri[3] = L'\0';

        int found = 0;
        for (j = 0; j < count; j++) {
            if (wcscmp(arr[j].tri, tri) == 0) {
                arr[j].count++;
                found = 1;
                break;
            }
        }
        if (!found && count < MAX_TRI) {
            wcscpy(arr[count].tri, tri);
            arr[count].count = 1;
            count++;
        }
    }

    /* 3) total */
    total = 0;
    for (i = 0; i < count; i++)
        total += arr[i].count;

    /* 4) Сортировка выбором по убыванию count */
    for (i = 0; i < count - 1; i++) {
        int maxIdx = i;
        for (j = i + 1; j < count; j++)
            if (arr[j].count > arr[maxIdx].count)
                maxIdx = j;
        if (maxIdx != i) {
            Trigram tmp = arr[i];
            arr[i] = arr[maxIdx];
            arr[maxIdx] = tmp;
        }
    }

    /* 5) Заполняем stat */
    stat->total = total;
    stat->unique = count;
    topN = count < TOP_N ? count : TOP_N;

    for (i = 0; i < topN; i++) {
        stat->top[i] = arr[i];
        if (total > 0)
            stat->top[i].percent =
                (double)arr[i].count / total * 100.0;
    }

    free(arr);
    free(clean);
}

void printTrigramStat(const TrigramStat *stat)
{
    int i;
    for (i = 0; i < TOP_N && i < stat->unique; i++) {
        wprintf(L"%d) %ls %d %.0f%%\n",
                i + 1,
                stat->top[i].tri,
                stat->top[i].count,
                stat->top[i].percent);
    }
}