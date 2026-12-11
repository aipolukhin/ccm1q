/* Inverse of slot_flag_or_empty (0043955b), from its code: 1 when the slot's first byte
   has flag 4 or 8 or its second word is 0, else 0.  The state is not changed, so the
   value is read by the same rule: 1 when it is the call's, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_slot_flag_or_empty_holds(const unsigned char *slot, int value)
{
  return value == ((slot[0] & 0xc) != 0 || ((const unsigned int *)slot)[1] == 0);
}
