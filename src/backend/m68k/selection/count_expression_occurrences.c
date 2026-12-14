#include "compiler_abi.h"
#include "expression_operands.h"

extern int same_expression_count;
extern int same_expression_target;
extern int first_same_expression;
void count_same_expression(SdsExpression *);
int count_expression_occurrences(int tree, int target)
{
  same_expression_count = 0;
  same_expression_target = target;
  first_same_expression = 0;
  ccm_walk_tree_preorder((SdsExpression *)tree, count_same_expression);
  return same_expression_count;
}
