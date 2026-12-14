#include "expression_operands.h"

int same_expression(const SdsExpression *left, const SdsExpression *right)
{
  return expressions_equal(left, right, 0);
}
