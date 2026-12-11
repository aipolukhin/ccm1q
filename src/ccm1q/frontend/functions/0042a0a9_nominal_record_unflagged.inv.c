/* Inverse of nominal_record_unflagged (0042a0a9), from its code: 1 when the nominal record
   DAT_004bcc74 is set and its +4 word is 0, else 0.  The state is not changed, so the
   value is read by the same rule: 1 when it is the call's, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *nominal_record_unflagged_record __asm__("DAT_004bcc74");
int inv_nominal_record_unflagged_holds(int value)
{
  return value == (nominal_record_unflagged_record && !nominal_record_unflagged_record[1]);
}
