/* Inverse of frame_low_offset (0044762b), from its code: a record of kind 96 (+0x14) gives
   its +4 when below the bound, else the bound; of kind 102 the lowest of the bound and,
   along its cells (+0, while of kind 81), the frame places (tag 2 at bit 28 of +4: the
   low 28 bits sign-extended from bit 27); another kind the bound.  The state is not
   changed, so the value is read by the same rule (inv_frame_low_offset_holds: 1 when it
   is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_frame_low_offset_holds(const unsigned int *record, int bound, int value)
{
  const unsigned int *cell;
  int low = bound;
  if ( ((const unsigned char *)record)[20] == 96 )
    low = (int)record[1] < bound ? (int)record[1] : bound;
  else if ( ((const unsigned char *)record)[20] == 102 )
    for ( cell = (const unsigned int *)record[0]; cell && ((const unsigned char *)cell)[20] == 81; cell = (const unsigned int *)cell[0] )
      if ( (cell[1] >> 28 & 7) == 2 )
      {
        int place = (int)((cell[1] & 0x0fffffffu) | (cell[1] & 0x08000000u ? 0xf0000000u : 0));
        if ( place < low )
          low = place;
      }
  return value == low;
}
