#include "palindrome.h"

static int expandAroundCenter(const wchar_t *text, int length,
                              int left, int right, int *outLeft) {
	while (left >= 0 && right < length && text[left] == text[right]) {
		left--;
		right++;
	}
	*outLeft = left + 1;
	// R - L + 1 = (right - 1) - (left + 1) + 1 = right - left - 1
	return right - left - 1;
}

void findLongestPalindrome(const wchar_t *text, int length,
                           int *outStart, int *outLen) {
	int bestStart = 0;
	int bestLen = 0;

	if (length <= 0) {
		*outStart = 0;
		*outLen = 0;
		return;
	}

	bestLen = 1;

	for (int center = 0; center < length; center++) {
		int left;

		// Палиндром нечётной длины
		int len = expandAroundCenter(text, length, center, center, &left);
		if (len > bestLen) {
			bestLen = len;
			bestStart = left;
		}

		// Палиндром чётной длины
		len = expandAroundCenter(text, length, center, center + 1, &left);
		if (len > bestLen) {
			bestLen = len;
			bestStart = left;
		}
	}

	*outStart = bestStart;
	*outLen = bestLen;
}
