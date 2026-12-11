/* Inverse of parse_parenthesized_condition (00414554), from its code: "(" expected
   (expect_token 13), the expression (parse_expression with the parse flags), ")"
   expected (expect_token 14), the expression's tree checked (check_const_assignments) and
   its value the value.  So the trace and the value are a member when the code run on them
   gives them (inv_parse_parenthesized_condition_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parse_parenthesized_condition_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count)
{
  return count == 4 && calls[0].kind == INV_DRIVER_EXPECT_TOKEN && calls[0].a == 13 && calls[1].kind == INV_DRIVER_PARSE_EXPRESSION
         && calls[1].a == (unsigned int)parse_flags && calls[2].kind == INV_DRIVER_EXPECT_TOKEN && calls[2].a == 14 && calls[3].kind == INV_DRIVER_CHECK_CONST
         && calls[3].a == calls[1].value && calls[3].value == value;
}
