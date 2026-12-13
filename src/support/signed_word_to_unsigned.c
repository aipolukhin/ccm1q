#include "compiler_abi.h"

unsigned int __cdecl signed_word_to_unsigned(int value);

unsigned int __cdecl signed_word_to_unsigned(int value)
{
    return (unsigned int)value;
}
