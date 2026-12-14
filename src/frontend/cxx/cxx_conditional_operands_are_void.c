/* Test both operand headers for void, testing the second operand only if the first is void. */
#include "compiler_abi.h"
#include "type_queries.h"

int cxx_conditional_operands_are_void(SdsExpression **left, SdsExpression **right)
{
    int left_is_void = header_is_void((unsigned char *)&(*left)->type_header);
    return left_is_void ? header_is_void((unsigned char *)&(*right)->type_header) : left_is_void;
}
