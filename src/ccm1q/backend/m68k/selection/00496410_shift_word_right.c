/* 00496410. Shift the word right and return its original low bit. */
#include "ccm1q_raw.h"

int __cdecl shift_word_right(unsigned int *word, int shift_count, int fill_top) __asm__("FUN_00496410");

int __cdecl shift_word_right(unsigned int *word, int shift_count, int fill_top)
{
    unsigned int original = *word;
    if (shift_count < 32)
    {
        /* x86 SHR masks the count from CL after the signed range check. */
        *word = (original >> ((unsigned int)shift_count & 31u))
            | (fill_top ? 0x80000000u : 0u);
    }
    else
    {
        *word = 0;
    }
    return original & 1u;
}
