/* 00420bbd find_single_occurrence (READ: the subtree equal to target_expression when the preorder walk (00420b7d) finds exactly one) */
#include "ccm1q_raw.h"
extern int same_expression_count __asm__("DAT_004b74ec");
extern int same_expression_target __asm__("DAT_004b74e8");
extern int first_same_expression __asm__("DAT_004b74e4");
extern void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");
extern void __cdecl count_same_expression(SdsNodeCandidate *) __asm__("FUN_00420b7d");
int __cdecl find_single_occurrence(SdsNodeCandidate *node, int target_expression) __asm__("FUN_00420bbd");

int __cdecl find_single_occurrence(SdsNodeCandidate *node, int target_expression)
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
