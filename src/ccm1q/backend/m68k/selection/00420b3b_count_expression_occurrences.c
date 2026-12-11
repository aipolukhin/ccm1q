/* 00420b3b count_expression_occurrences (READ: count, target, first reset; the preorder walk with count_same_expression; the count) */
#include "ccm1q_raw.h"
extern int same_expression_count __asm__("DAT_004b74ec");
extern int same_expression_target __asm__("DAT_004b74e8");
extern int first_same_expression __asm__("DAT_004b74e4");
extern int __cdecl ccm_walk_tree_preorder(int a1, void (__cdecl *a2)(int)) __asm__("FUN_00420960");
extern int __cdecl count_same_expression(int) __asm__("FUN_00420b7d");
int __cdecl count_expression_occurrences(int tree, int target) __asm__("FUN_00420b3b");

int __cdecl count_expression_occurrences(int tree, int target)
{
  same_expression_count = 0;
  same_expression_target = target;
  first_same_expression = 0;
  ccm_walk_tree_preorder(tree, (void (__cdecl *)(int))count_same_expression);
  return same_expression_count;
}
