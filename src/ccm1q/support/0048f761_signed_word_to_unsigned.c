/* 0048f761 keeps the two's-complement representation of a signed word. */
#include "ccm1q_raw.h"

unsigned int __cdecl signed_word_to_unsigned(int value) __asm__("FUN_0048f761");

unsigned int __cdecl signed_word_to_unsigned(int value)
{
    return (unsigned int)value;
}
