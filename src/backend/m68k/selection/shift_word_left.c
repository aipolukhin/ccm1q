/* Shift the word left and return its original high bit. */
#include "compiler_abi.h"

int __cdecl shift_word_left(unsigned int *word, int shift_count, unsigned int fill_bits);

int __cdecl shift_word_left(unsigned int *word, int shift_count, unsigned int fill_bits)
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
