/* Add one unsigned word and report the native carry test. */
#include "compiler_abi.h"

int __cdecl add32_carry(unsigned int *sum, const unsigned int *addend);

int __cdecl add32_carry(unsigned int *sum, const unsigned int *addend)
{
    *sum += *addend;
    /* The original reads the addend again after writing the sum. */
    return *addend > *sum;
}
