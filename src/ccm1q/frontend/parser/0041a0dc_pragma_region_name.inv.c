/* Inverse of pragma_region_name (0041a0dc), from its code: "(" expected (expect_pragma_open: a
   code not 0 given back); a token (mode 2); outside a function (flush_unit_block: the unit's
   pending blocks generated first) a string (58) not wide ('L' not its first text byte)
   copied into the name (copy_string_token, 256 bytes) names the region (set_region_name of
   0 and the name; a message for its complaint), the mode set again (set_mode), then the
   close (expect_pragma_close) its value; else the message (invalid argument, or not
   allowed inside a function) and the token's code the value.  The messages are trap stubs
   here.  So the trace of those calls and the value are a member when the code run on them
   gives them (inv_pragma_region_name_member: 1, or 0; -1 the messages' paths). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_pragma_region_name_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *open, *token, *copy;
  int k = 0;
  if ( k >= count || calls[k].kind != INV_DRIVER_EXPECT_OPEN )
    return 0;
  open = &calls[k++];
  if ( (short)open->value )
    return k == count && (short)value == (short)open->value;
  if ( k >= count || calls[k].kind != INV_DRIVER_SCAN_TOKEN || calls[k].b != 2 )
    return 0;
  token = &calls[k++];
  if ( k >= count || calls[k].kind != INV_DRIVER_FLUSH_UNIT )
    return 0;
  if ( !calls[k++].value )
    return -1;   /* (not allowed inside a function: the message) */
  if ( (short)token->value != 58 || (token->c & 0xff) == 76 )
    return -1;   /* (an invalid argument: the message) */
  if ( k >= count || calls[k].kind != INV_DRIVER_COPY_STRING || calls[k].a != token->a || calls[k].c != 256 )
    return 0;
  copy = &calls[k++];
  if ( !copy->value )
    return -1;   /* (an invalid argument: the message) */
  if ( k >= count || calls[k].kind != INV_DRIVER_SET_REGION || calls[k].a || calls[k].b != copy->b )
    return 0;
  if ( calls[k++].value )
    return -1;   /* (set_region_name's complaint: the message) */
  if ( k >= count || calls[k].kind != INV_DRIVER_SET_MODE )
    return 0;
  ++k;
  if ( k >= count || calls[k].kind != INV_DRIVER_EXPECT_CLOSE )
    return 0;
  return k + 1 == count && (short)value == (short)calls[k].value;
}
