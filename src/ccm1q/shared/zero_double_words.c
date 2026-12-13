/* Store the two output words of floating zero. */
#include "compiler_abi.h"

unsigned int *__cdecl zero_double_words(unsigned int *words);

unsigned int *__cdecl zero_double_words(unsigned int *words)
{
    words[0] = 0;
    words[1] = 0;
    return words;
}
