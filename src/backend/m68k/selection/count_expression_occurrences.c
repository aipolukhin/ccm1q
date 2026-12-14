#include "compiler_abi.h"
#include "expression_operands.h"

int count_expression_occurrences(SdsExpression *tree, const SdsExpression *target)
{
  same_expression_count = 0;
  same_expression_target = target;
  first_same_expression = 0;
  ccm_walk_tree_preorder(tree, count_same_expression);
  return same_expression_count;
}
