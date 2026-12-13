/* Add two unsigned two-word integers and return the carry out of the high word. */
#include "compiler_abi.h"
int __cdecl add64(unsigned int *high_part, unsigned int *low_part, unsigned int *addend_high, unsigned int *addend_low);

int __cdecl add64(unsigned int *high_part, unsigned int *low_part, unsigned int *addend_high, unsigned int *addend_low)
{
  int low_carry;

  *low_part += *addend_low;
  low_carry = *addend_low > *low_part;
  *high_part += low_carry + *addend_high;
  if ( low_carry )
    return *addend_high >= *high_part;
  else
    return *addend_high > *high_part;
}
