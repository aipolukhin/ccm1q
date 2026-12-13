/* Negate the right operand into separate storage before adding. */
#include "compiler_abi.h"

extern unsigned int negate_fp(unsigned int *negated, unsigned int *operand);
extern int ccm_add_fp(unsigned int *result, const unsigned int *left, const unsigned int *right);
int ccm_subtract_fp(unsigned int *result, const unsigned int *left, unsigned int *right)
{
    unsigned int negated_right[2];
    negate_fp(negated_right, right);
    return ccm_add_fp(result, left, negated_right);
}
