/* Test both operand headers for void, testing the second operand only if the first is void. */
#include "compiler_abi.h"
extern int __cdecl header_is_void(unsigned char *header_bytes);
int __cdecl cxx_conditional_operands_are_void(SdsExpression **left, SdsExpression **right);

int __cdecl cxx_conditional_operands_are_void(SdsExpression **left, SdsExpression **right)
{
    int left_is_void = header_is_void((unsigned char *)&(*left)->type_header);
    return left_is_void ? header_is_void((unsigned char *)&(*right)->type_header) : left_is_void;
}
