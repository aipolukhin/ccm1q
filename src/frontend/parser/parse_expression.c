/* Parse a full expression starting at the lowest precedence. */
#include "ccm1q_types.h"

extern ccm1q_expression_view *__cdecl parse_nested(int minimum_priority, int parse_flags)
;
ccm1q_expression_view *__cdecl parse_expression(int parse_flags);

ccm1q_expression_view *__cdecl parse_expression(int parse_flags)
{
    return parse_nested(0, parse_flags);
}
