/* 0048f271. Word equality, including values with the top bit set. */
#include "ccm1q_raw.h"

int __cdecl signed_words_equal(int left, int right) __asm__("FUN_0048f271");

int __cdecl signed_words_equal(int left, int right)
{
    return left == right;
}
