/* Inverse of peek_token (0041a8b7), from its code: the next token read (next_token) and
   pushed back (unget_token), the value it.  So the trace (the two records) gives the value
   (inv_peek_token_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_peek_token_member(int value, const InvDriverCall *calls, int count)
{
  return count == 2 && calls[0].kind == INV_DRIVER_NEXT_TOKEN && (int)calls[0].value == value && calls[1].kind == INV_DRIVER_UNGET_TOKEN;
}
