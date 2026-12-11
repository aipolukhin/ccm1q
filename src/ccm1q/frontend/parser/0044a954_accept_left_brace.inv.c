/* Inverse of accept_left_brace (0044a954), from its code: a next token (next_token) that is
   '{' (39) gives 1; another is pushed back (unget_token) and gives 0.  So the trace gives the
   value (inv_accept_left_brace_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_accept_left_brace_member(int value, const InvDriverCall *calls, int count)
{
  if ( count < 1 || calls[0].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  if ( calls[0].value == 39 )
    return count == 1 && value == 1;
  return count == 2 && calls[1].kind == INV_DRIVER_UNGET_TOKEN && value == 0;
}
