/* Convert each value branch of conditional opcodes 96 and 97 in order, or convert the leaf for assignment. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *target, SdsExpression *value, int argument_index);
SdsExpression *__cdecl cxx_convert_reference_return(SdsTypeHeader *target, SdsExpression *value, int argument_index);

/* O(number of visited conditional nodes plus conversions) time, O(tree depth) stack. */
SdsExpression *__cdecl cxx_convert_reference_return(SdsTypeHeader *target, SdsExpression *value, int argument_index)
{
    if (value->opcode != EXPR_CONDITIONAL && value->opcode != EXPR_CONDITIONAL_EFFECTS)
        return convert_for_assignment(target, value, argument_index);

    SdsExpression *true_value = cxx_convert_reference_return(target, (SdsExpression *)value->high_word_or_right, argument_index);
    SdsExpression *false_value = cxx_convert_reference_return(target, (SdsExpression *)value->flags_or_third, argument_index);
    value->high_word_or_right = (unsigned int)true_value;
    value->flags_or_third = (unsigned int)false_value;
    return value;
}
