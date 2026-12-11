/* 0048f888 tests the sign in the high word of a target double. */
#include "ccm1q_raw.h"

int __cdecl fp_sign_bit(const unsigned int *words) __asm__("FUN_0048f888");

int __cdecl fp_sign_bit(const unsigned int *words)
{
    return ((const unsigned char *)words)[3] >> 7;
}
