/* 0048f734 keeps all bits of the unsigned input in the signed result. */
#include "ccm1q_raw.h"

int __cdecl unsigned_word_to_signed(unsigned int value) __asm__("FUN_0048f734");

int __cdecl unsigned_word_to_signed(unsigned int value)
{
    return (int)value;
}
