#include "compiler_abi.h"
extern int same_expression_count;
extern int same_expression_target;
extern int first_same_expression;
extern void __cdecl ccm_walk_tree_preorder(SdsExpression *node, void (__cdecl *callback)(SdsExpression *));
extern void __cdecl count_same_expression(SdsExpression *);
int __cdecl find_single_occurrence(SdsExpression *node, int target_expression);

int __cdecl find_single_occurrence(SdsExpression *node, int target_expression)
{
  same_expression_count = 0;
  same_expression_target = target_expression;
  first_same_expression = 0;
  ccm_walk_tree_preorder(node, count_same_expression);
  if ( same_expression_count == 1 )
    return first_same_expression;
  else
    return 0;
}
