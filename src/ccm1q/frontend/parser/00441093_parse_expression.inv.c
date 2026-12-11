/* Inverse of parse_expression (00441093), from its code: parse_nested from priority 0 with
   the parse flags, its node the value.  So the trace (the one call) and the value are a
   member when the code run on the flags gives them (inv_parse_expression_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parse_expression_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_PARSE_NESTED && !calls[0].a && calls[0].b == (unsigned int)parse_flags && calls[0].value == value;
}
