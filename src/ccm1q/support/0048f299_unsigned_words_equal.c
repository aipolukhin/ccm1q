/* 0048f299. This entry compares the same 32-bit representation as 0048f271. */
#include "ccm1q_raw.h"

int __cdecl unsigned_words_equal(unsigned int left, unsigned int right) __asm__("FUN_0048f299");

int __cdecl unsigned_words_equal(unsigned int left, unsigned int right)
{
    return left == right;
}
