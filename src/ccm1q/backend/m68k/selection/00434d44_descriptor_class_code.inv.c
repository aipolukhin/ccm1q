/* Inverse of descriptor_class_code (00434d44), from its code: 2 + bit 0 + 4 * bit 1,
   less 2 when bits 2..16 (the argument count) are 0.  The eight codes 0..7 are distinct:
   each gives bit 0, bit 1 and whether the count is 0 (the other bits any); none else. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_descriptor_class_code(int code, int *bit0, int *bit1, int *no_count)
{
  if ( code < 0 || code > 7 )
    return 0;
  *bit1 = code >= 4, *bit0 = code & 1;
  *no_count = (code & 2) == 0;
  return 1;
}
