/* Inverse of take_pending_mode_flag (0047847b), from its code: the flag DAT_004b9912 (a
   signed byte) given and cleared.  So the flag now is 0 and the one before the value's
   byte (inv_take_pending_mode_flag_holds: 1 when the value is a byte and the flag 0 now,
   0 not; the flag before (signed char)value). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char pending_mode_flag_take __asm__("DAT_004b9912");
int inv_take_pending_mode_flag_holds(int value)
{
  return !pending_mode_flag_take && value == (signed char)value;
}
