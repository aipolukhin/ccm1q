/* Parse a full expression starting at the lowest precedence. */
#include "compiler_records.h"

SdsExpression *parse_nested(int minimum_priority, int parse_flags);
SdsExpression *parse_expression(int parse_flags)
{
    return parse_nested(0, parse_flags);
}
