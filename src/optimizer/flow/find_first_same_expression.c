#include "compiler_abi.h"
#include "expression_operands.h"

extern int same_expression_count;
extern int same_expression_target;
extern int first_same_expression;
void count_same_expression(SdsExpression *);
int find_first_same_expression(SdsExpression *node, int target_expression)
{
  same_expression_count = 0;
  same_expression_target = target_expression;
  first_same_expression = 0;
  ccm_walk_tree_preorder(node, count_same_expression);
  return first_same_expression;
}
