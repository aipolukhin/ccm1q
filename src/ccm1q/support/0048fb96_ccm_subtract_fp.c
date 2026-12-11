/* 0048fb96. Negate the right operand into separate storage before adding. */
#include "ccm1q_raw.h"

extern unsigned int __cdecl negate_fp(unsigned int *negated, _DWORD *operand) __asm__("FUN_0048f954");
extern int __cdecl ccm_add_fp(unsigned int *result, const unsigned int *left, const unsigned int *right) __asm__("FUN_0048f97a");
int __cdecl ccm_subtract_fp(unsigned int *result, const unsigned int *left, unsigned int *right) __asm__("FUN_0048fb96");

int __cdecl ccm_subtract_fp(unsigned int *result, const unsigned int *left, unsigned int *right)
{
    unsigned int negated_right[2];
    negate_fp(negated_right, right);
    return ccm_add_fp(result, left, negated_right);
}
