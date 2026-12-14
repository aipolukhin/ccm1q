/* Parse at the requested precedence, then apply any pending indirection. */
#include "compiler_records.h"

SdsExpression *parse_operator(
    int minimum_priority, int parse_flags, ccm1q_u8 *pending_indirection);
SdsExpression *make_indirection(SdsExpression *node);
SdsExpression *parse_nested(int minimum_priority, int parse_flags)
{
    /* parse_operator supplies the flag in the first byte of this slot. */
    ccm1q_u8 pending_indirection[4];
    SdsExpression *node = parse_operator(minimum_priority, parse_flags, pending_indirection);
    if (pending_indirection[0])
        node = make_indirection(node);
    return node;
}
