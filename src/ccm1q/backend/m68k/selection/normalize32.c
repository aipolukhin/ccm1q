/* Shift a nonzero mantissa word until its high bit is set. */
#include "compiler_abi.h"

extern int __cdecl leading_zero_count(int word);
extern int __cdecl shift_word_left(unsigned int *word, int shift_count, unsigned int fill_bits);
int __cdecl normalize32(unsigned int *mantissa);

int __cdecl normalize32(unsigned int *mantissa)
{
    if (!*mantissa || (*mantissa & 0x80000000u))
        return 0;
    int shift_count = leading_zero_count((int)*mantissa);
    shift_word_left(mantissa, shift_count, 0);
    return shift_count;
}
