/* Word equality, including values with the top bit set. */
#include "compiler_abi.h"

int __cdecl signed_words_equal(int left, int right);

int __cdecl signed_words_equal(int left, int right)
{
    return left == right;
}
