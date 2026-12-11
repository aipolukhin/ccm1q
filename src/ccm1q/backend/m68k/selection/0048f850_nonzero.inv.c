/* Inverse of nonzero (0048f850), from its code: 0 exactly for the doubles whose words
   are 0 but the first word's sign bit (+0 and -0), 1 for the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_nonzero(unsigned int care[2], unsigned int bits[2])
{
  care[0] = 0x7fffffff, care[1] = 0xffffffff;
  bits[0] = 0, bits[1] = 0;
}
