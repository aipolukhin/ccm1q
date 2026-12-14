#include "compiler_abi.h"
#include "expression_operands.h"

SdsExpression *find_single_occurrence(SdsExpression *tree, const SdsExpression *target)
{
  return count_expression_occurrences(tree, target) == 1 ? first_same_expression : 0;
}
