/* Inverse of fold_to_width (0048f6e1), from its code: the value's bits under
   low_bit_masks[width] are kept; the bits above are set when signed is requested and the
   value has the width's sign bit (sign_bit_masks[width], under the mask), else cleared.
   So the values folding to `folded` are those with its low bits (*low_bits), any bits
   above, when folded is a fold (its high bits all set exactly when the sign rule says);
   none else (returns 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int low_bit_masks_fold[34] __asm__("DAT_004b5550");
extern int sign_bit_masks_fold[34] __asm__("DAT_004b54c8");

int inv_fold_to_width(unsigned int folded, int bit_width, int signed_requested, unsigned int *low_bits)
{
  unsigned int mask = (unsigned int)low_bit_masks_fold[bit_width];
  *low_bits = folded & mask;
  if ( signed_requested && ((unsigned int)sign_bit_masks_fold[bit_width] & *low_bits) )
    return folded == (*low_bits | ~mask);
  return folded == *low_bits;
}
