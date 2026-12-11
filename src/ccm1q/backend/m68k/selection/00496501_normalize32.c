/* 00496501. Shift a nonzero mantissa word until its high bit is set. */
#include "ccm1q_raw.h"

extern int __cdecl leading_zero_count(int word) __asm__("FUN_004966a0");
extern BOOL __cdecl shift_word_left(unsigned int *word, int shift_count, unsigned int fill_bits) __asm__("FUN_0049646b");
int __cdecl normalize32(unsigned int *mantissa) __asm__("FUN_00496501");

int __cdecl normalize32(unsigned int *mantissa)
{
    if (!*mantissa || (*mantissa & 0x80000000u))
        return 0;
    int shift_count = leading_zero_count((int)*mantissa);
    shift_word_left(mantissa, shift_count, 0);
    return shift_count;
}
