/* Inverse of expect_token (0045519a), from its code: the next token (next_token) is the
   expected one, the value it; another is pushed back (unget_token) and reported missing with
   the expected token's character (report_error_with_value: a trap stub, -1).  So the trace
   gives the token (inv_expect_token_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_expect_token_member(int expected, int value, const InvDriverCall *calls, int count)
{
  if ( count < 1 || calls[0].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  if ( (int)calls[0].value != expected )
    return count == 2 && calls[1].kind == INV_DRIVER_UNGET_TOKEN ? -1 : 0;
  return count == 1 && value == expected;
}
