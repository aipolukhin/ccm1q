/* 00408237 conditional_statement_value (READ: c ? a : b as a statement: bb_ebcc(LNOT(c)), a's block, a jump, b's block, the join) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern int __cdecl bb_ebcc(int) __asm__("FUN_00408da0");
extern int bb_beg() __asm__("FUN_00407a5a");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern int current_block __asm__("DAT_004bd66c");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
void __cdecl conditional_statement_value(int conditional_tree) __asm__("FUN_00408237");

void __cdecl conditional_statement_value(int conditional_tree)
{
  SdsNodeCandidate *negated_test; // eax
  int false_jump; // [esp+Ch] [ebp-8h]
  int end_jump; // [esp+10h] [ebp-4h]

  negated_test = make_logical_not(*(SdsNodeCandidate **)(conditional_tree + 28));
  false_jump = bb_ebcc((int)negated_test);
  bb_beg();
  add_statement_expression(*(_DWORD *)(conditional_tree + 32));
  end_jump = ccm1q_record_existing(current_block);
  bb_beg();
  set_jump_target(false_jump, current_block);
  add_statement_expression(*(_DWORD *)(conditional_tree + 36));
  bb_beg();
  set_jump_target(end_jump, current_block);
}
