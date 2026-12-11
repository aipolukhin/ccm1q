/* Inverse of bv_set (00410dff), from its code: the bit of the vector (its word walked down
   the chunks; past them the template error) set for a nonzero value, else cleared; the
   value the mask (set) or its complement (cleared).  So the bit after gives the value's
   being (set: nonzero; clear: 0) and the bit before any; inv_bv_set_holds reads one call. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_set[32] __asm__("DAT_004a1ed0");

int inv_bv_set_holds(const unsigned int *vector, unsigned int bit, int nonzero, unsigned int value)
{
  int set = inv_bv_test_holds(vector, bit, 1) == 1;
  return set == (nonzero != 0) && value == (nonzero ? bit_masks_set[bit & 31] : ~bit_masks_set[bit & 31]);
}
