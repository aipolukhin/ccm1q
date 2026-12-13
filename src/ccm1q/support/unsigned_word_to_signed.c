#include "compiler_abi.h"

int __cdecl unsigned_word_to_signed(unsigned int value);

int __cdecl unsigned_word_to_signed(unsigned int value)
{
    return (int)value;
}
