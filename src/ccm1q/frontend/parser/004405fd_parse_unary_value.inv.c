/* Inverse of parse_unary_value (004405fd), from its code: parse_unary with the parse flags
   into its own pending flag; a pending indirection applied (make_indirection), else the
   node the value.  So the trace and the value are a member when the code run on them
   gives them (inv_parse_unary_value_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parse_unary_value_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count)
{
  if ( count < 1 || calls[0].kind != INV_DRIVER_PARSE_UNARY || calls[0].a != (unsigned int)parse_flags )
    return 0;
  if ( !(calls[0].out & 0xff) )
    return count == 1 && calls[0].value == value;
  return count == 2 && calls[1].kind == INV_DRIVER_MAKE_INDIRECTION && calls[1].a == calls[0].value && calls[1].value == value;
}
