/* Inverse of keep_deepest_block (0045404b), from its code: the block's flag 0x400 (+4)
   cleared; its kept block (+0x88) the given one when there was none or the kept one's
   depth (+0x14, signed) was lower; the value the kept one.  So the value gives, by ways:
   (1) replaced: the value the given one, the kept one before none or any of lower depth;
   (2) kept: the value the kept one before (its depth not lower).  The flag bit before
   any.  The ways, 0 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_keep_deepest_block(const unsigned int *block, const unsigned int *given, const unsigned int *value)
{
  int ways = 0;
  if ( (block[1] & 0x400) || (const unsigned int *)block[34] != value )
    return 0;
  if ( value == given )
    ways |= 1;
  if ( !((int)value[5] < (int)given[5]) )
    ways |= 2;
  return ways;
}
