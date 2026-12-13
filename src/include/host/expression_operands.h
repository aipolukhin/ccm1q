#ifndef CCM1Q_EXPRESSION_OPERANDS_H
#define CCM1Q_EXPRESSION_OPERANDS_H

#include "../compiler_records.h"
#include "compiler_operators.h"

static inline int expression_is_literal(const SdsExpression *expression)
{
    return expression->opcode == EXPR_CONSTANT && !(expression->flags & EXPR_STACK_OFFSET);
}

unsigned int ccm_expression_identity(const SdsExpression *tree);

#endif
