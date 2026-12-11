/* Inverse of header_is_function (00485c39), from its code: derivation kind 2.  So 1 has
   that shape, 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_header_is_function(int value, InvHeaderShape *shapes, int *complement)
{
  inv_header_is_pointer_shape_any(&shapes[0]);
  shapes[0].kind_equal = 1, shapes[0].kind_bits = 2;
  *complement = !value;
  return 1;
}
