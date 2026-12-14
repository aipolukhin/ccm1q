#ifndef CCM1Q_EXPRESSION_OPERANDS_H
#define CCM1Q_EXPRESSION_OPERANDS_H

#include "../compiler_records.h"
#include "compiler_operators.h"

static inline int expression_is_literal(const SdsExpression *expression)
{
    return expression->opcode == EXPR_CONSTANT && !(expression->flags & EXPR_STACK_OFFSET);
}

SdsExpression *copy_expression_tree(const void *source);
SdsExpression *backend_clone_expression_form(SdsExpression *source, int tracking_mode);
SdsExpression *cxx_copy_saved_argument_tree(const SdsExpression *saved_expression,
                                            SdsSymbol *previous_formals, SdsSymbol **active_formals);
SdsExpression *cxx_call_with_implicit_object(SdsSymbol *method, SdsExpression *object,
                                             SdsExpression *arguments);
SdsExpression *cxx_copy_stable_object_expression(const void *source);
SdsExpression *decay_operand(void *operand_record);
int constant_condition(SdsExpression *condition, unsigned char *truth_value);

SdsExpression *make_typed_constant(unsigned int value, const void *type_header);
SdsExpression *make_comma_expression(int opcode, void *left_operand, void *right_operand);
SdsExpression *make_logical_not(void *operand_record);

SdsExpression *make_assignment(int opcode, void *target, void *value);
SdsExpression *make_indirection(void *operand_record);
SdsExpression *make_unary_node(unsigned char opcode, void *operand, const void *type_header);

unsigned int ccm_expression_identity(const SdsExpression *tree);

#endif
