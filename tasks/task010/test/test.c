#include <stdio.h>
#include <wchar.h>
#include <locale.h>
#include <assert.h>
#include "../include/palindrome.h"
#include "../include/trigram.h"

static void testPal(void)
{
    wchar_t buf[256];
    int len = findLongestPalindrome(L"абв радар гд", buf, 256);
    assert(len == 5);
    assert(wcscmp(buf, L"радар") == 0);
    wprintf(L"[PASS] testPal\n");
}

static void testTri(void)
{
    TrigramStat stat;
    collectTrigrams(L"абвг абвр абвгд", &stat);
    assert(stat.total > 0);
    assert(wcscmp(stat.top[0].tri, L"абв") == 0);
    assert(stat.top[0].count == 3);
    wprintf(L"[PASS] testTri\n");
}

int main(void)
{
    setlocale(LC_ALL, "");
    testPal();
    testTri();
    wprintf(L"Все тесты пройдены\n");
    return 0;
}
