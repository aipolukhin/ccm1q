#include "expression_operands.h"

int expressions_equal(int left_address, int right_address, int comparison_mode);

int same_expression(const SdsExpression *left, const SdsExpression *right)
{
  return expressions_equal((int)left, (int)right, 0);
}
