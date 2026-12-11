/* Inverse of push_diagnostic_position (0041ba4c), from its code: the saved position
   (DAT_004b73e0) becomes the position (the alternate one under DAT_004be4d2) and a nonzero
   argument the position; the value the position after.  So the position before is the
   saved one after, the saved one before any; the argument the position after when it
   changed, else 0 (or the position itself: *either). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int diagnostic_position_alternate_push __asm__("DAT_004bdcb0");
extern int saved_diagnostic_position_push __asm__("DAT_004b73e0");
extern int diagnostic_position_push __asm__("DAT_004bdcac");
extern char alternate_positions_push __asm__("DAT_004be4d2");

int inv_push_diagnostic_position(int value, int *position_before, int *argument, int *either)
{
  int after = alternate_positions_push ? diagnostic_position_alternate_push : diagnostic_position_push;
  if ( after != value )
    return 0;
  *position_before = saved_diagnostic_position_push;
  *argument = after != *position_before ? after : 0, *either = after == *position_before && after;
  return 1;
}
