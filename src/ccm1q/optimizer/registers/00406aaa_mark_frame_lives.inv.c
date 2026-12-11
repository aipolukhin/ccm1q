/* Inverse of mark_frame_lives (00406aaa), from its code: over the index chunks each event
   flagged 1 gets the frame offset as its minimum when that is lower (signed); with a
   variable, an event flagged 2 starts a life at the offset (kind 2) and one flagged 4 a
   dead life at the next event (add_location_life).  So the chunks after give: the offset,
   with a variable its start records' value (exact: *low = *high), else any not below every
   flagged entry's minimum ([*low, INT_MAX]); the minimums before: one below the offset
   kept, one equal to it any not below it.  1, or 0 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_mark_frame_lives(const unsigned char *variable, int *low, int *high)
{
  unsigned int and_flags;
  int highest, value, starts;
  if ( inv_mark_register_lives_scan(variable, 2, &and_flags, &highest, &value, &starts) < 0 || starts == 2 )
    return 0;
  if ( starts )
    return *low = *high = value, value >= highest;
  *low = highest, *high = 0x7fffffff;
  return 1;
}
