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
    int n, i, j, count, total, topN;

    memset(stat, 0, sizeof(TrigramStat));
    n = (int)wcslen(text);
    if (n < 3) return;

    arr = calloc(MAX_TRI, sizeof(Trigram));
    if (!arr) return;
    count = 0;

    for (i = 0; i <= n - 3; i++) {
        if (!iswalpha((wint_t)text[i]) ||
            !iswalpha((wint_t)text[i + 1]) ||
            !iswalpha((wint_t)text[i + 2]))
            continue;

        wchar_t tri[4];
        for (j = 0; j < 3; j++)
            tri[j] = towlower((wint_t)text[i + j]);
        tri[3] = L'\0';

        /* ищем существующую или добавляем новую */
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

    /* считаем общее число триграмм */
    total = 0;
    for (i = 0; i < count; i++)
        total += arr[i].count;

    /* сортировка выбором по убыванию count */
    for (i = 0; i < count - 1; i++) {
        int maxIdx = i;
        for (j = i + 1; j < count; j++) {
            if (arr[j].count > arr[maxIdx].count)
                maxIdx = j;
        }
        if (maxIdx != i) {
            Trigram tmp = arr[i];
            arr[i] = arr[maxIdx];
            arr[maxIdx] = tmp;
        }
    }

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
