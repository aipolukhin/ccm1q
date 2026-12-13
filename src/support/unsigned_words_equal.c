#include "compiler_abi.h"

int __cdecl unsigned_words_equal(unsigned int left, unsigned int right);

int __cdecl unsigned_words_equal(unsigned int left, unsigned int right)
{
    return left == right;
}
