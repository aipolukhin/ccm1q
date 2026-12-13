/* Dispatch a binary expression to its comma, arithmetic, shift, bitwise or comparison
 * constructor. */
#include "ccm1q_types.h"
#include "compiler_operators.h"
/* A node begins with its type header. */
extern ccm1q_expression_view *__cdecl make_comma_expression(ccm1q_i32, ccm1q_expression_view *, ccm1q_expression_view *);
extern ccm1q_expression_view *__cdecl make_bitwise_expression(ccm1q_i32, ccm1q_type_header_view *, ccm1q_type_header_view *);
extern ccm1q_expression_view *__cdecl make_shift_expression(ccm1q_i32, ccm1q_type_header_view *, ccm1q_type_header_view *);
extern ccm1q_expression_view *__cdecl make_addition_expression(ccm1q_expression_view *, ccm1q_expression_view *);
extern ccm1q_expression_view *__cdecl make_multiplication_expression(ccm1q_expression_view *, ccm1q_expression_view *);
extern ccm1q_expression_view *__cdecl make_comparison_expression(ccm1q_i32, ccm1q_expression_view *, ccm1q_expression_view *);
extern ccm1q_expression_view *__cdecl make_division_expression(ccm1q_expression_view *, ccm1q_expression_view *, ccm1q_i32);
extern ccm1q_expression_view *__cdecl make_remainder_expression(ccm1q_type_header_view *, ccm1q_type_header_view *);
extern ccm1q_expression_view *__cdecl make_subtraction_expression(ccm1q_expression_view *, ccm1q_expression_view *);
extern ccm1q_expression_view *__cdecl ccm1q_constructor_diagnostic(char *);
extern char s_bother[];
ccm1q_expression_view *__cdecl make_binary_expression(ccm1q_i32, ccm1q_expression_view *, ccm1q_expression_view *);
ccm1q_expression_view *__cdecl make_binary_expression(ccm1q_i32 opcode, ccm1q_expression_view *first, ccm1q_expression_view *second)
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
        return make_remainder_expression((ccm1q_type_header_view *)first, (ccm1q_type_header_view *)second);
    case EXPR_SHIFT_RIGHT: case EXPR_SHIFT_LEFT:
        return make_shift_expression(opcode, (ccm1q_type_header_view *)first, (ccm1q_type_header_view *)second);
    case EXPR_BITWISE_AND: case EXPR_BITWISE_XOR: case EXPR_BITWISE_OR:
        return make_bitwise_expression(opcode, (ccm1q_type_header_view *)first, (ccm1q_type_header_view *)second);
    case EXPR_EQUAL:
    case EXPR_NOT_EQUAL:
    case EXPR_LESS:
    case EXPR_GREATER:
    case EXPR_LESS_EQUAL:
    case EXPR_GREATER_EQUAL:
        return make_comparison_expression(opcode, first, second);
    default:
        return ccm1q_constructor_diagnostic(s_bother);
    }
}
