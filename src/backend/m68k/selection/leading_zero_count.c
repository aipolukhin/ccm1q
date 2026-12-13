/* Count leading zero bits in a nonzero word. */
#include "compiler_abi.h"

int __cdecl leading_zero_count(int word);

int __cdecl leading_zero_count(int word)
{
    return word ? __builtin_clz((unsigned int)word) : 0;
}
