/* Inverse of fits_unsigned (0048f5b0), from its code: 1 when the number has no bit
   outside low_bit_masks[width] ((1 << width) - 1, so the numbers 0..mask), 0 else.

   inv_fits_unsigned: that mask (the numbers giving 1 are those whose bits lie in it). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int low_bit_masks_inverse[34] __asm__("DAT_004b5550");

unsigned int inv_fits_unsigned(int width)
{
  return (unsigned int)low_bit_masks_inverse[width];
}
