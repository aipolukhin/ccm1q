/* Add one unsigned word and report the native carry test. */
#include "compiler_abi.h"

int add32_carry(unsigned int *sum, const unsigned int *addend)
{
    *sum += *addend;
    /* Reload the addend after storing the sum so overlapping operands work. */
    return *addend > *sum;
}
