/* Inverse of register_mask_cost (00420896), from its code: 2 for the flag, 4 per bit of the
   mask's low 16, 12 per bit of 16..23.  So the value is 2f + 4a + 12b with a and b those
   counts: the preimages are the masks with such counts (bits 24 up any) and the flag
   (inv_register_mask_cost_holds: 1 when the mask and flag give the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_register_mask_cost_holds(unsigned int mask, int flag, int value)
{
  return value == (flag ? 2 : 0) + 4 * __builtin_popcount(mask & 0xffffu) + 12 * __builtin_popcount(mask & 0xff0000u);
}
