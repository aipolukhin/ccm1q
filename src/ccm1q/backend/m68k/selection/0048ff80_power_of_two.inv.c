/* Inverse of power_of_two (0048ff80), from its code: for a number 1..2^30 the out-of-range
   and inexact flags cleared, the scan down sign_bit_masks_below from width 31 stops at
   the first entry below the number, power_value is sign_bit_masks[width] (the power at or
   above it), power_exponent width - 1, inexact when that power is not the number; else
   only the out-of-range flag set (the others as they were).  So the state gives the
   numbers: exact, the power; inexact, the numbers between the entry below and the power
   ([*low, *high], 1); out of range, every number but 1..2^30 (2). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int power_state_inverse[4] __asm__("DAT_004bb918");   /* out of range, inexact, value, exponent */
extern int sign_bit_masks_below_inverse[] __asm__("DAT_004b54c4");

int inv_power_of_two(int *low, int *high)
{
  int width = power_state_inverse[3] + 1;
  if ( power_state_inverse[0] )
    return *low = 1, *high = 0x40000000, 2;
  if ( !power_state_inverse[1] )
    return *low = *high = power_state_inverse[2], 1;
  *low = sign_bit_masks_below_inverse[width] + 1, *high = power_state_inverse[2] - 1;
  return 1;
}
