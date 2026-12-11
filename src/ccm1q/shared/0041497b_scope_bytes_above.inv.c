/* Inverse of scope_bytes_above (0041497b), from its code: below the nesting depth
   (DAT_004be870) the sum of the scope sizes (DAT_004be7f0 halfwords) above the level given
   up to the depth, else 0.  The sums do not increase with the level, so the levels giving
   a value are one range (from -1, the lowest the walk reads within the table, upwards; a
   0 value's range open above) (inv_scope_bytes_above: 1 and the range in *low, *high when
   there are some, 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int block_nesting_depth_above __asm__("DAT_004be870");
extern unsigned short scope_sizes_above[64] __asm__("DAT_004be7f0");
int inv_scope_bytes_above(int value, int *low, int *high)
{
  int depth = block_nesting_depth_above, level, sum = 0, found = 0;
  if ( depth > 63 || depth < -1 )
    return -1;
  if ( !value )
    *low = depth, *high = 0x7fffffff, found = 1;   /* (every level from the depth up: 0) */
  /* (down from the depth: the sum grows by each level's size) */
  for ( level = depth - 1; level >= -1; --level )
  {
    sum += scope_sizes_above[level + 1];
    if ( sum == value )
    {
      if ( !found )
        *high = level, found = 1;
      *low = level;
    }
    else if ( sum > value )
      break;
  }
  return found;
}
