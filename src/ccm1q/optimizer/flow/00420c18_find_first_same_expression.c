/* 00420c18 find_first_same_expression (READ: count_same_expression over a preorder walk: the first) */
#include "ccm1q_raw.h"
extern int same_expression_count __asm__("DAT_004b74ec");
extern int same_expression_target __asm__("DAT_004b74e8");
extern int first_same_expression __asm__("DAT_004b74e4");
extern void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");
extern void __cdecl count_same_expression(SdsNodeCandidate *) __asm__("FUN_00420b7d");
int __cdecl find_first_same_expression(SdsNodeCandidate *node, int target_expression) __asm__("FUN_00420c18");

int __cdecl find_first_same_expression(SdsNodeCandidate *node, int target_expression)
{
  same_expression_count = 0;
  same_expression_target = target_expression;
  first_same_expression = 0;
  ccm_walk_tree_preorder(node, count_same_expression);
  return first_same_expression;
}
