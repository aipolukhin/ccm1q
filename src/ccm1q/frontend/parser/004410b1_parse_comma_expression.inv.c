/* Inverse of parse_comma_expression (004410b1), from its code: parse_operator from
   priority 0 (a full, comma, expression) with the parse flags and the caller's shape flag,
   its node the value.  So the trace (the one call) and the value are a member when the
   code run on the flags and the flag's address gives them
   (inv_parse_comma_expression_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parse_comma_expression_member(int parse_flags, unsigned int shape_flag, unsigned int value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_PARSE_OPERATOR && !calls[0].a && calls[0].b == (unsigned int)parse_flags && calls[0].c == shape_flag
         && calls[0].value == value;
}
