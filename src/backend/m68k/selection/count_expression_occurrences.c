#include "compiler_abi.h"
extern int same_expression_count;
extern int same_expression_target;
extern int first_same_expression;
extern int __cdecl ccm_walk_tree_preorder(int, void (__cdecl *)(int));
extern int __cdecl count_same_expression(int);
int __cdecl count_expression_occurrences(int tree, int target);

int __cdecl count_expression_occurrences(int tree, int target)
{
  same_expression_count = 0;
  same_expression_target = target;
  first_same_expression = 0;
  ccm_walk_tree_preorder(tree, (void (__cdecl *)(int))count_same_expression);
  return same_expression_count;
}
