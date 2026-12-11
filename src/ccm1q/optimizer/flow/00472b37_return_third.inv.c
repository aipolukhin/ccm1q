/* Inverse of return_third (00472b37), from its code: the third argument is the value.  So
   the value gives it; the first two any.  1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_return_third(unsigned int value, unsigned int *third)
{
  *third = value;
  return 1;
}
