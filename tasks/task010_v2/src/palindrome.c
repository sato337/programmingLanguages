#include <wchar.h>
#include <wctype.h>
#include <string.h>
#include <stdlib.h>
#include "palindrome.h"

static int isPal(const wchar_t *s, int len)
{
    int i;
    for (i = 0; i < len / 2; i++) {
        if (towlower((wint_t)s[i]) !=
            towlower((wint_t)s[len - 1 - i]))
            return 0;
    }
    return 1;
}

int findLongestPalindrome(const wchar_t *text,
                          wchar_t *buffer,
                          int bufferSize)
{
    int n = (int)wcslen(text);
    int i, m, bestLen = 0, bestStart = 0, copyLen;
    wchar_t *clean;

    buffer[0] = L'\0';
    if (n == 0)
        return 0;

    /* 1) Оставляем только буквы */
    clean = malloc(((size_t)n + 1) * sizeof(wchar_t));
    if (!clean)
        return 0;

    m = 0;
    for (i = 0; i < n; i++) {
        if (iswalpha((wint_t)text[i]))
            clean[m++] = text[i];
    }
    clean[m] = L'\0';

    if (m == 0) {
        free(clean);
        return 0;
    }

    /* 2) Ищем самый длинный палиндром в clean */
    for (i = 0; i < m; i++) {
        int len;
        for (len = m - i; len > bestLen; len--) {
            if (isPal(clean + i, len)) {
                bestLen = len;
                bestStart = i;
                break;
            }
        }
    }

    if (bestLen == 0) {
        free(clean);
        return 0;
    }

    /* 3) Копируем в buffer (не длиннее bufferSize - 1) */
    copyLen = bestLen;
    if (copyLen > bufferSize - 1)
        copyLen = bufferSize - 1;

    wmemcpy(buffer, clean + bestStart, copyLen);
    buffer[copyLen] = L'\0';
    free(clean);
    return bestLen;
}
