/* Inverse of ispvol (00485f64), from its code: a pointer (else an internal error); 1
   without opt_2f; else ccm_qualifier_test(128, 2) of the pointed-to type (a base step).
   So 1 has the pointer shapes, with opt_2f those whose pointed-to type (steps 1) is a
   qualifier-test shape; 0 the rest of the pointers. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_2f_ispvol __asm__("DAT_004be66f");

int inv_ispvol(int value, InvHeaderShape *shapes, int *complement)
{
  int n, k, inner_complement;
  if ( !opt_2f_ispvol )
  {
    inv_header_is_pointer_shape_any(&shapes[0]);
    shapes[0].self_pointer = 1;
    *complement = !value;
    return 1;
  }
  n = inv_ccm_qualifier_test(128, 2, 1, shapes, &inner_complement);
  for ( k = 0; k < n; ++k )
    shapes[k].self_pointer = 1, shapes[k].steps = 1;
  *complement = !value;   /* (of the pointers: a header not a pointer is an internal error) */
  return n;
}
