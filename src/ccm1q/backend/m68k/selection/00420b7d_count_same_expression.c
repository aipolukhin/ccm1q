/* 00420b7d count_same_expression (READ: walker callback: counts the nodes ccm_same_expression to same_expression_target, keeps the first) */
#include "ccm1q_raw.h"
extern int first_same_expression __asm__("DAT_004b74e4");
extern int same_expression_count __asm__("DAT_004b74ec");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern int same_expression_target __asm__("DAT_004b74e8");
void __cdecl count_same_expression(SdsNodeCandidate *node) __asm__("FUN_00420b7d");

void __cdecl count_same_expression(SdsNodeCandidate *node)
{
  if ( ccm_same_expression((int)node, same_expression_target) )
  {
    if ( !same_expression_count )
      first_same_expression = (int)node;
    ++same_expression_count;
  }
}
