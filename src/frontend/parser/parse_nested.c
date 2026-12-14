/* Parse at the requested precedence, then apply any pending indirection. */
#include "compiler_records.h"
#include "expression_operands.h"
#include "expression_parser.h"

SdsExpression *parse_nested(int minimum_priority, int parse_flags)
{
    unsigned char pending_indirection;
    SdsExpression *node = parse_operator(minimum_priority, parse_flags, &pending_indirection);
    return apply_pending_indirection(node, &pending_indirection);
}
