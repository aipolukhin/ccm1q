/* 00494ba4. Keep the high two words of the unsigned mantissa product. */
#include "ccm1q_raw.h"

extern unsigned int __cdecl multiply32(unsigned int *product_high, unsigned int *product_low,
                                       const unsigned int *factor, const unsigned int *other_factor) __asm__("FUN_0049655a");
extern BOOL __cdecl add32_carry(unsigned int *sum, const unsigned int *addend) __asm__("FUN_004964cb");
BOOL __cdecl ccm_multiply_mantissas(unsigned int *product_high, unsigned int *product_low,
    const unsigned int *left_high, const unsigned int *left_low,
    const unsigned int *right_high, const unsigned int *right_low) __asm__("FUN_00494ba4");

BOOL __cdecl ccm_multiply_mantissas(unsigned int *product_high, unsigned int *product_low,
    const unsigned int *left_high, const unsigned int *left_low,
    const unsigned int *right_high, const unsigned int *right_low)
{
    unsigned int middle_word, discarded_low_word;
    unsigned int left_cross_high, left_cross_low;
    unsigned int right_cross_high, right_cross_low;
    multiply32(&middle_word, &discarded_low_word, left_low, right_low);
    multiply32(&left_cross_high, &left_cross_low, left_low, right_high);
    multiply32(&right_cross_high, &right_cross_low, left_high, right_low);
    multiply32(product_high, product_low, left_high, right_high);

    unsigned int middle_carry = add32_carry(&middle_word, &left_cross_low);
    middle_carry += add32_carry(&middle_word, &right_cross_low);
    unsigned int high_carry = add32_carry(product_low, &middle_carry);
    high_carry += add32_carry(product_low, &left_cross_high);
    high_carry += add32_carry(product_low, &right_cross_high);
    return add32_carry(product_high, &high_carry);
}
