#include "compiler_abi.h"
#include "expression_operands.h"

SdsExpression *find_first_same_expression(SdsExpression *tree, const SdsExpression *target)
{
  count_expression_occurrences(tree, target);
  return first_same_expression;
}
