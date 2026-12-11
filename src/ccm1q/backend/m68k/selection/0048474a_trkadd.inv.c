/* Inverse of trkadd (0048474a), from its code: "trkadd:" under opt_37 (stdout); a floating
   expression (ccm_header_is_floating) is not tracked, the value the test's; another is
   tracked for the register (track_register_expression), the value its.  So the trace (the
   floating test's record, the tracking's pre-order record) gives the register and the
   expression (inv_trkadd_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_trkadd_member(int tracked_register, unsigned int tracked_expression, unsigned int value, const InvDriverCall *calls, int count)
{
  if ( count < 1 || calls[0].kind != INV_DRIVER_IS_FLOATING || calls[0].a != tracked_expression )
    return 0;
  if ( calls[0].value )
    return count == 1 && value == calls[0].value;
  return count == 2 && calls[1].kind == INV_DRIVER_TRACK_EXPR && (int)calls[1].a == tracked_register && calls[1].b == tracked_expression
         && calls[1].value == value;
}
