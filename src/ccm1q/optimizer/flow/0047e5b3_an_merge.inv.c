/* Inverse of an_merge (0047e5b3), from its code: back from the action's previous (+4) over
   the kinds 5..9, 20, 23..25, 28, 29, the last one passed (the action itself for none)
   the value at the first of another known kind or at none (an unknown kind the template
   error).  So the value is read by the same walk (inv_an_merge_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_an_merge_holds(const unsigned int *action, const unsigned int *value)
{
  const unsigned int *at, *last = action;
  for ( at = (const unsigned int *)action[1]; at; last = at, at = (const unsigned int *)at[1] )
  {
    int k = ((const unsigned char *)at)[21];
    if ( (k >= 1 && k <= 4) || (k >= 10 && k <= 19) || k == 21 || k == 26 || k == 27 || k == 30 )
      return value == last;
    if ( !((k >= 5 && k <= 9) || k == 20 || (k >= 23 && k <= 25) || k == 28 || k == 29) )
      return -1;
  }
  return value == last;
}
