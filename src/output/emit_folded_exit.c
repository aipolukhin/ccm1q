#include "compiler_abi.h"
extern int __cdecl condition_code(SdsTypeHeader *condition, int jump_pair);
extern int __cdecl set_statement_position(int);
extern unsigned int __cdecl emit_pending_label(unsigned int, unsigned int, int);
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int __cdecl put_internal_label_line(unsigned int);
void __cdecl emit_folded_exit(int statement, SdsTypeHeader *condition, unsigned int target_label, char *branch_comment);

void __cdecl emit_folded_exit(int statement, SdsTypeHeader *condition, unsigned int target_label, char *branch_comment)
{
  unsigned int jump_pair[2] = { target_label, 0 };
  int branch_code = condition_code(condition, (int)jump_pair);
  if ( statement )
  {
    set_statement_position(statement);
    emit_pending_label(0, *(unsigned int *)(statement + 12), 1);
  }
  emit_jump_to_label(branch_code, target_label, branch_comment);
  if ( jump_pair[1] )
    put_internal_label_line(jump_pair[1]);
}
