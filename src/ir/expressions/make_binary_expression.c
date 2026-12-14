/* Dispatch a binary expression to its comma, arithmetic, shift, bitwise or comparison
 * constructor. */
#include "compiler_records.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
SdsExpression *make_bitwise_expression(ccm1q_i32, SdsTypeHeader *, SdsTypeHeader *);
SdsExpression *make_addition_expression(SdsExpression *, SdsExpression *);
SdsExpression *make_multiplication_expression(SdsExpression *, SdsExpression *);
SdsExpression *make_comparison_expression(ccm1q_i32, SdsExpression *, SdsExpression *);
SdsExpression *make_division_expression(SdsExpression *, SdsExpression *, ccm1q_i32);
SdsExpression *make_remainder_expression(SdsExpression *first, SdsExpression *second);
SdsExpression *make_subtraction_expression(SdsExpression *, SdsExpression *);
extern char s_bother[];
SdsExpression *make_binary_expression(int opcode, SdsExpression *first, SdsExpression *second)
{
    switch (opcode) {
    case EXPR_COMMA: case EXPR_COMMA_KEEP_OPERANDS:
        return make_comma_expression(opcode, first, second);
    case EXPR_ADD:
        return make_addition_expression(first, second);
    case EXPR_SUBTRACT:
        return make_subtraction_expression(first, second);
    case EXPR_MULTIPLY:
        return make_multiplication_expression(first, second);
    case EXPR_DIVIDE:
        return make_division_expression(first, second, 0);
    case EXPR_REMAINDER:
        return make_remainder_expression(first, second);
    case EXPR_SHIFT_RIGHT: case EXPR_SHIFT_LEFT:
        return make_shift_expression(opcode, first, second);
    case EXPR_BITWISE_AND: case EXPR_BITWISE_XOR: case EXPR_BITWISE_OR:
        return make_bitwise_expression(opcode, &first->type_header, &second->type_header);
    case EXPR_EQUAL:
    case EXPR_NOT_EQUAL:
    case EXPR_LESS:
    case EXPR_GREATER:
    case EXPR_LESS_EQUAL:
    case EXPR_GREATER_EQUAL:
        return make_comparison_expression(opcode, first, second);
    default:
        report_internal_error(s_bother);
    }
}
