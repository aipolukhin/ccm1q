/* 004148eb define_label_here (READ: the label's pending jumps (+0x0c cells: next, jump block) targeted at the current block (set_jump_target, not with flag 0x200; C++: 0042b46e), then its +0x0c the current block and +8 1) */
#include "ccm1q_raw.h"
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl cxx_resolve_goto_scope_mark(const void *label_record, const void *pending_goto, int statement_flags) __asm__("FUN_0042b46e");
extern char opt_50_dialect __asm__("DAT_004be690");
int __cdecl define_label_here(int label_record, int statement_flags) __asm__("FUN_004148eb");

int __cdecl define_label_here(int label_record, int statement_flags)
{
  _DWORD *pending_goto; // [esp+Ch] [ebp-8h]

  for ( pending_goto = *(_DWORD **)(label_record + 12); pending_goto; pending_goto = (_DWORD *)*pending_goto )
  {
    if ( (statement_flags & 0x200) == 0 )
      set_jump_target(pending_goto[1], current_block);
    if ( opt_50_dialect )
      statement_flags = cxx_resolve_goto_scope_mark((const void *)label_record, pending_goto, statement_flags);
  }
  *(_DWORD *)(label_record + 12) = current_block;
  *(_BYTE *)(label_record + 8) = 1;
  return label_record;
}
