/* Shift the dividend through the carry flag and insert one
 * quotient bit at a time. The divisor is read after each pair of shifts. */
#include "compiler_abi.h"

extern int __cdecl shift_word_left(unsigned int *word, int count, unsigned int fill);
void __cdecl divide_word_pair(unsigned int *remainder, unsigned int *quotient, const unsigned int *divisor);

void __cdecl divide_word_pair(unsigned int *remainder, unsigned int *quotient, const unsigned int *divisor)
{
    for (int bit = 0; bit < 32; ++bit) {
        int carry = shift_word_left(quotient, 1, 0);
        if (shift_word_left(remainder, 1, carry) || *divisor <= *remainder) {
            *remainder -= *divisor;
            ++*quotient;
        }
    }
}
