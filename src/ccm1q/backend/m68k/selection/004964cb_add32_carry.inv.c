/* Inverse of add32_carry (004964cb), from its code: sum += addend, the carry its value.
   So the word before is the sum less the addend; 0 when the value is not its carry. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add32_carry(unsigned int sum_after, unsigned int addend, int value, unsigned int *sum)
{
  *sum = sum_after - addend;
  return (addend > sum_after) == (value != 0);
}
