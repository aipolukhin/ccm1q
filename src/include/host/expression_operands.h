#ifndef CCM1Q_EXPRESSION_OPERANDS_H
#define CCM1Q_EXPRESSION_OPERANDS_H

#include "../compiler_records.h"
#include "compiler_operators.h"

static inline int expression_is_literal(const SdsExpression *expression)
{
    return expression->opcode == EXPR_CONSTANT && !(expression->flags & EXPR_STACK_OFFSET);
}

SdsExpression *copy_expression_tree(const void *source);
SdsExpression *cxx_copy_stable_object_expression(const void *source);
SdsExpression *decay_operand(void *operand_record);

unsigned int ccm_expression_identity(const SdsExpression *tree);

#endif
