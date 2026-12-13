/* Parse at the requested precedence, then apply any pending indirection. */
#include "ccm1q_types.h"

extern ccm1q_expression_view *__cdecl parse_operator(
    int minimum_priority, int parse_flags, ccm1q_u8 *pending_indirection);
extern ccm1q_expression_view *__cdecl make_indirection(ccm1q_expression_view *node)
;
ccm1q_expression_view *__cdecl parse_nested(int minimum_priority, int parse_flags);

ccm1q_expression_view *__cdecl parse_nested(int minimum_priority, int parse_flags)
{
    /* parse_operator supplies the flag in the first byte of this slot. */
    ccm1q_u8 pending_indirection[4];
    ccm1q_expression_view *node = parse_operator(minimum_priority, parse_flags, pending_indirection);
    if (pending_indirection[0])
        node = make_indirection(node);
    return node;
}
