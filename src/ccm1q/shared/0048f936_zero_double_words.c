/* 0048f936. Store the two output words of floating zero. */
#include "ccm1q_raw.h"

unsigned int *__cdecl zero_double_words(unsigned int *words) __asm__("FUN_0048f936");

unsigned int *__cdecl zero_double_words(unsigned int *words)
{
    words[0] = 0;
    words[1] = 0;
    return words;
}
