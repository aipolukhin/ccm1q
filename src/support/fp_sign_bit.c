#include "compiler_abi.h"

int fp_sign_bit(const unsigned int *words)
{
    return *words >> 31;
}
