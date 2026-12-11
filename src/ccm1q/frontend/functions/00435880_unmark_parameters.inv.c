/* Inverse of unmark_parameters (00435880), from its code: mark_parameters' walk, each record
   losing flag 8 (+8) instead.  So the trace is a member by mark_parameters' rule with the
   bit clear (inv_unmark_parameters_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_unmark_parameters_member(unsigned int value, const InvDriverCall *calls, int count)
{
  return inv_mark_parameters_member(0, value, calls, count);
}
