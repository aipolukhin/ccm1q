/* Inverse of filter_operator_token (0044104c), from its code: the argument is not read; the
   next token (next_token); one below 0x35 with a priority in operator_table (byte 2 * token)
   is the value, another is given back (unget_token) and the value 0.  So the trace (the
   next_token record, then unget_token's when given back) and the value are a member when
   so; the argument any (inv_filter_operator_token_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern const signed char operator_table_filter[] __asm__("DAT_004a6750");

int inv_filter_operator_token_member(unsigned int value, const InvDriverCall *calls, int count)
{
  unsigned int token;
  if ( count < 1 || calls[0].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  token = calls[0].value;
  if ( token < 0x35 && operator_table_filter[2 * token] )
    return count == 1 && value == token;
  return count == 2 && calls[1].kind == INV_DRIVER_UNGET_TOKEN && value == 0;
}
