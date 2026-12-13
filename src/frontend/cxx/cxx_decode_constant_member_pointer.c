/* Decode a constant displacement, a member record, or its cast wrapper. Preserve the cast type when resolving the wrapped constant. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsSymbol *__cdecl cxx_resolve_member_pointer_constant(SdsExpression *expression, SdsSymbol *expected_owner, int *member_offset, int *virtual_offset);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset);

int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset)
{
    *member = 0;
    SdsExpression *expression = *expression_slot;
    if (expression->opcode == EXPR_CONSTANT) {
        *member_offset = (int)expression->value_or_left;
        *virtual_offset = 0;
        return 1;
    }
    if (expression->opcode == EXPR_SYMBOL) {
        *member = cxx_resolve_member_pointer_constant(expression, owner, member_offset, virtual_offset);
        return 1;
    }
    if (expression->opcode == EXPR_CONVERT) {
        SdsExpression *operand = (SdsExpression *)expression->value_or_left;
        if (operand->opcode == EXPR_SYMBOL) {
            *member = cxx_resolve_member_pointer_constant(operand, owner, member_offset, virtual_offset);
            copy_words8((unsigned int *)&operand->type_header, (const unsigned int *)&expression->type_header);
            *expression_slot = operand;
            return 1;
        }
    }
    return 0;
}
