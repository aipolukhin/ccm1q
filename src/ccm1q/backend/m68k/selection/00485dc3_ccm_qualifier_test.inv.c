/* Inverse of ccm_qualifier_test (00485dc3), from its code: past array derivations (kind 3,
   a base step each) the first header decides: no derivation, its qualifiers meeting the
   qualifier mask; a function (kind 2), 0; another kind, the kind meeting the kind mask.
   So 1 has the shapes (arrays stripped) of a qualifier bit of the mask without
   derivations, or a kind bit of the mask but not kind 2; 0 the rest (complement). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_qualifier_test(unsigned int qualifier_mask, unsigned int kind_mask, int value, InvHeaderShape *shapes, int *complement)
{
  int n = 0, bit;
  for ( bit = 0; bit < 8; ++bit )
    if ( qualifier_mask >> bit & 1 )
    {
      inv_header_is_pointer_shape_any(&shapes[n]);
      shapes[n].strip_arrays = 1, shapes[n].kind_equal = 1, shapes[n].kind_bits = 0;
      shapes[n].qualifier_care = 1 << bit, shapes[n].qualifier_bits = 1 << bit, ++n;
    }
  for ( bit = 0; bit < 8; ++bit )
    if ( kind_mask >> bit & 1 )
    {
      inv_header_is_pointer_shape_any(&shapes[n]);
      shapes[n].strip_arrays = 1, shapes[n].kind_care = 1 << bit, shapes[n].kind_bits = 1 << bit, shapes[n].kind_not = 2, ++n;
    }
  *complement = !value;
  return n;
}
