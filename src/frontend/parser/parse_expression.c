/* Parse a full expression starting at the lowest precedence. */
#include "compiler_records.h"
#include "expression_parser.h"

SdsExpression *parse_expression(int parse_flags)
{
    return parse_nested(0, parse_flags);
}
