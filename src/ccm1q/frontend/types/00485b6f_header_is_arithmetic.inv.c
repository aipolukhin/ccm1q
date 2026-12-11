/* Inverse of header_is_arithmetic (00485b6f), from its code: ccm_header_is_integer or
   ccm_header_is_floating: no derivations and a base kind of either's class mask.  So 1
   has that shape (the two masks' union), 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_header_is_arithmetic(int value, InvHeaderShape *shapes, int *complement)
{
  inv_header_is_pointer_shape_any(&shapes[0]);
  shapes[0].derived = 0, shapes[0].base_kinds = (inv_ccm_header_is_integer() | inv_ccm_header_is_floating()) & 0xffff;
  *complement = !value;
  return 1;
}
