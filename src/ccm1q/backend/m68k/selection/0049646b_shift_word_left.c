/* 0049646b. Shift the word left and return its original high bit. */
#include "ccm1q_raw.h"

BOOL __cdecl shift_word_left(unsigned int *word, int shift_count, unsigned int fill_bits) __asm__("FUN_0049646b");

BOOL __cdecl shift_word_left(unsigned int *word, int shift_count, unsigned int fill_bits)
{
    unsigned int original = *word;
    if (shift_count < 32)
    {
        /* x86 SHL masks the count from CL after the signed range check. */
        *word = (original << ((unsigned int)shift_count & 31u)) | fill_bits;
    }
    else
    {
        *word = 0;
    }
    return original >> 31;
}
