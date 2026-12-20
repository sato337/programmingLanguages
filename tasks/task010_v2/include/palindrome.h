#ifndef PALINDROME_H
#define PALINDROME_H

#include <wchar.h>

/* Ищет самый длинный палиндром в text, пишет в buffer */
int findLongestPalindrome(const wchar_t *text,
                          wchar_t *buffer,
                          int bufferSize);

#endif
