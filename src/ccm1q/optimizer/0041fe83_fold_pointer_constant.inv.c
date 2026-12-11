/* Inverse of fold_pointer_constant (0041fe83), from its code: the constant folded
   unsigned to its class's width (2 bytes for classes 10, 20, else 4), then to the target
   size; the value the word after.  So by inv_fold_to_width twice: the word after must be a
   fold to the target size and its bits a fold to the class width; the word before has
   its low bits under the narrower width, the rest any (*low_bits, *care). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int low_bit_masks_pointer[34] __asm__("DAT_004b5550");

int inv_fold_pointer_constant(unsigned int folded, int source_type_class, int target_size, unsigned int *low_bits, unsigned int *care)
{
  int class_bytes = source_type_class == 10 || source_type_class == 20 ? 2 : 4;
  unsigned int target_low, class_low;
  if ( !inv_fold_to_width(folded, 8 * target_size, 0, &target_low) )   /* a fold to the target size */
    return 0;
  if ( !inv_fold_to_width(target_low, 8 * class_bytes, 0, &class_low) )   /* its bits under the class width */
    return 0;
  *care = (unsigned int)low_bit_masks_pointer[8 * class_bytes] & (unsigned int)low_bit_masks_pointer[8 * target_size];
  *low_bits = folded;
  return 1;
}
