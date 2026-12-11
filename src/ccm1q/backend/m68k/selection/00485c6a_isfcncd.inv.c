/* Inverse of isfcncd (00485c6a), from its code: a function (kind 2) whose descriptor
   (nonzero: else an internal error) has flag 2.  So 1 has that shape, 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_isfcncd(int value, InvHeaderShape *shapes, int *complement)
{
  int ignored;
  inv_header_is_function(1, shapes, &ignored);
  shapes[0].descriptor_flag2 = 1;
  *complement = !value;
  return 1;
}
