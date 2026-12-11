/* 0049661f. Shift the dividend through the carry flag and insert one
 * quotient bit at a time. The divisor is read after each pair of shifts. */
#include "ccm1q_raw.h"

extern BOOL __cdecl shift_word_left(unsigned int *word, int count, unsigned int fill) __asm__("FUN_0049646b");
void __cdecl divide_word_pair(unsigned int *remainder, unsigned int *quotient, const unsigned int *divisor) __asm__("FUN_0049661f");

void __cdecl divide_word_pair(unsigned int *remainder, unsigned int *quotient, const unsigned int *divisor)
{
    for (int bit = 0; bit < 32; ++bit) {
        BOOL carry = shift_word_left(quotient, 1, 0);
        if (shift_word_left(remainder, 1, carry) || *divisor <= *remainder) {
            *remainder -= *divisor;
            ++*quotient;
        }
    }
}
