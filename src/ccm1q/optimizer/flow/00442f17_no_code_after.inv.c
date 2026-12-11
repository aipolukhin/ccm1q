/* Inverse of no_code_after (00442f17), from its code: along the actions (by word 0) from
   the given one, whether none is a code action (is_code_action: kind 1..4).  So the value
   is read by the same walk (inv_no_code_after_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_no_code_after_holds(const unsigned int *action, int value)
{
  for ( ; action; action = (const unsigned int *)action[0] )
    if ( ((const unsigned char *)action)[21] && ((const unsigned char *)action)[21] <= 4 )
      return value == 0;
  return value == 1;
}
