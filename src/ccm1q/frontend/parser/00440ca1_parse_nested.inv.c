/* Inverse of parse_nested (00440ca1), from its code: parse_operator from the minimum
   priority with the parse flags into its own shape flag; a pending indirection (the flag
   set) applied (make_indirection), else the operator's node the value.  So the trace
   (the operator's call with the flag after, the indirection) and the value are a member
   when the code run on them gives them (inv_parse_nested_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parse_nested_member(int minimum_priority, int parse_flags, unsigned int value, const InvDriverCall *calls, int count)
{
  if ( count < 1 || calls[0].kind != INV_DRIVER_PARSE_OPERATOR || calls[0].a != (unsigned int)minimum_priority || calls[0].b != (unsigned int)parse_flags )
    return 0;
  if ( !(calls[0].out & 0xff) )
    return count == 1 && calls[0].value == value;
  return count == 2 && calls[1].kind == INV_DRIVER_MAKE_INDIRECTION && calls[1].a == calls[0].value && calls[1].value == value;
}
