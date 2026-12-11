/* 004966a0. Count leading zero bits in a nonzero word. */
#include "ccm1q_raw.h"

int __cdecl leading_zero_count(int word) __asm__("FUN_004966a0");

int __cdecl leading_zero_count(int word)
{
    return word ? __builtin_clz((unsigned int)word) : 0;
}
