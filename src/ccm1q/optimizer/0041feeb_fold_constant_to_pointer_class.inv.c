/* Inverse of fold_constant_to_pointer_class (0041feeb), from its code: the constant
   folded unsigned to its class's width (2 bytes for classes 10, 20, else 4).  So by
   inv_fold_to_width: its low bits, the rest any. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_fold_constant_to_pointer_class(unsigned int folded, int target_type_class, unsigned int *low_bits)
{
  int class_bytes = target_type_class == 10 || target_type_class == 20 ? 2 : 4;
  return inv_fold_to_width(folded, 8 * class_bytes, 0, low_bits);
}
