/* Inverse of negate_fp (0048f954), from its code: the first word's sign bit flipped,
   the second word copied (its value).  One operand gives each result: flip back. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_negate_fp(const unsigned int *negated, unsigned int *operand)
{
  unsigned int first = negated[0] ^ 0x80000000u, second = negated[1];
  operand[0] = first, operand[1] = second;
}
