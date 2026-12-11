/* Inverse of spill_temporary_register (004213c7), from its code: tmpreg(rule, 0) (reserve the
   rule's register or materialize the value busy in it), then ccm_release_register of the
   rule's register byte (+6), its value the value.  So the trace of those two calls and the
   value are a member when the code run on them gives them (inv_spill_temporary_register_member:
   1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_spill_temporary_register_member(const unsigned char *rule, unsigned int value, const InvDriverCall *calls, int count)
{
  return count == 2 && calls[0].kind == INV_DRIVER_TMPREG && calls[0].a == (unsigned int)rule && calls[0].b == 0
         && calls[1].kind == INV_DRIVER_RELEASE_REGISTER && calls[1].a == rule[6] && calls[1].value == value;
}
