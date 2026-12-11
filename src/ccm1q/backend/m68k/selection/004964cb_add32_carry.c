/* 004964cb. Add one unsigned word and report the native carry test. */
#include "ccm1q_raw.h"

BOOL __cdecl add32_carry(unsigned int *sum, const unsigned int *addend) __asm__("FUN_004964cb");

BOOL __cdecl add32_carry(unsigned int *sum, const unsigned int *addend)
{
    *sum += *addend;
    /* The original reads the addend again after writing the sum. */
    return *addend > *sum;
}
