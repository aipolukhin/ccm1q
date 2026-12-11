/* 0045008c emit_conditional_branch (READ: condition code of an expression (00421dc1) then emit_jump_to_label) */
#include "ccm1q_raw.h"
extern int __cdecl condition_code(SdsTypeHeaderCandidate *condition, int jump_pair) __asm__("FUN_00421dc1");
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
void __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *condition, unsigned int target_label, char *branch_comment) __asm__("FUN_0045008c");

void __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *condition, unsigned int target_label, char *branch_comment)
{
  unsigned int jump_pair[2] = { target_label, 0 };
  int branch_code = condition_code(condition, (int)jump_pair);
  emit_jump_to_label(branch_code, target_label, branch_comment);
  if ( jump_pair[1] )
    put_internal_label_line(jump_pair[1]);
}
