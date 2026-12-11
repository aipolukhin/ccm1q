/* 004500de emit_folded_exit (READ: 00421dc1, the pending label, the jump (genblk's folded exit)) */
#include "ccm1q_raw.h"
extern int __cdecl condition_code(SdsTypeHeaderCandidate *condition, int jump_pair) __asm__("FUN_00421dc1");
extern int __cdecl set_statement_position(int) __asm__("FUN_00447959");
extern unsigned int __cdecl emit_pending_label(unsigned int, unsigned int, int) __asm__("FUN_004478f9");
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
void __cdecl emit_folded_exit(int statement, SdsTypeHeaderCandidate *condition, unsigned int target_label, char *branch_comment) __asm__("FUN_004500de");

void __cdecl emit_folded_exit(int statement, SdsTypeHeaderCandidate *condition, unsigned int target_label, char *branch_comment)
{
  unsigned int jump_pair[2] = { target_label, 0 };
  int branch_code = condition_code(condition, (int)jump_pair);
  if ( statement )
  {
    set_statement_position(statement);
    emit_pending_label(0, *(_DWORD *)(statement + 12), 1);
  }
  emit_jump_to_label(branch_code, target_label, branch_comment);
  if ( jump_pair[1] )
    put_internal_label_line(jump_pair[1]);
}
