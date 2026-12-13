#include "compiler_abi.h"

int __cdecl fp_sign_bit(const unsigned int *words);

int __cdecl fp_sign_bit(const unsigned int *words)
{
    return ((const unsigned char *)words)[3] >> 7;
}
