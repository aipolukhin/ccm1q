/* Inverse of header_is_scalar (00485cd7), from its code: arithmetic, or a pointer, or (in
   the opt_50 dialect) derivation kind bit 0x10.  So 1 has the union of those shapes, 0 the
   rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_50_dialect_scalar __asm__("DAT_004be690");

int inv_header_is_scalar(int value, InvHeaderShape *shapes, int *complement)
{
  int n = 0, ignored;
  n += inv_header_is_arithmetic(1, &shapes[n], &ignored);
  n += inv_header_is_pointer(1, &shapes[n], &ignored);
  if ( opt_50_dialect_scalar )
    inv_header_is_pointer_shape_any(&shapes[n]), shapes[n].kind_care = 0x10, shapes[n].kind_bits = 0x10, ++n;
  *complement = !value;
  return n;
}
