#include "compiler_abi.h"

int fp_sign_bit(const unsigned int *words)
{
    return ((const unsigned char *)words)[3] >> 7;
}
