/* Inverse of header_is_byte_pointer (00485be3), from its code: a pointer whose depth-1
   kind is 0 and whose base kind is 0.  So 1 has that shape, 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_header_is_byte_pointer(int value, InvHeaderShape *shapes, int *complement)
{
  int ignored;
  inv_header_is_pointer(1, shapes, &ignored);
  shapes[0].kind1_zero = 1, shapes[0].base_kinds = 1;
  *complement = !value;
  return 1;
}
