/* 00409669 bb_esw_conditional (READ: bb_esw's selector that is a conditional (96/97): a temporary of its type (make_temporary); the condition branched on (bb_ebcc), a new block (bb_beg), the temporary assigned the third operand (make_assignment 51 of a copy, add_statement_expression), the join jump recorded (ccm1q_record_existing of the current block), a new block the condition's target (set_jump_target), the temporary assigned the second operand, a new block the join's target, the split effects added; then the switch on the temporary (bb_esw). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern int __cdecl bb_ebcc(int) __asm__("FUN_00408da0");
extern int bb_beg() __asm__("FUN_00407a5a");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern int current_block __asm__("DAT_004bd66c");
extern void __cdecl set_jump_target(int jump_block, int target_block) __asm__("FUN_00409767");
extern _DWORD *__cdecl bb_esw(int, SdsNodeCandidate *) __asm__("FUN_00409379");
_DWORD *__cdecl bb_esw_conditional(int switch_record, _DWORD *conditional, int split_effects) __asm__("FUN_00409669");

_DWORD *__cdecl bb_esw_conditional(int switch_record, _DWORD *conditional, int split_effects)
{
  SdsNodeCandidate *temporary_copy_first; // eax
  SdsNodeCandidate *temporary_copy_second; // eax
  SdsNodeCandidate *third_operand; // [esp-4h] [ebp-28h]
  SdsNodeCandidate *second_operand; // [esp-4h] [ebp-28h]
  int condition_jump; // [esp+Ch] [ebp-18h]
  SdsTypeHeaderCandidate conditional_type; // [esp+10h] [ebp-14h] BYREF
  SdsNodeCandidate *assignment; // [esp+18h] [ebp-Ch]
  int join_jump; // [esp+1Ch] [ebp-8h]
  SdsNodeCandidate *temporary; // [esp+20h] [ebp-4h]

  copy_words8(&conditional_type, conditional);
  temporary = make_temporary(&conditional_type);
  condition_jump = bb_ebcc(conditional[7]);
  bb_beg();
  third_operand = (SdsNodeCandidate *)conditional[9];
  temporary_copy_first = copy_expression_tree(temporary);
  assignment = make_assignment(51, temporary_copy_first, third_operand);
  add_statement_expression((int)assignment);
  join_jump = ccm1q_record_existing(current_block);
  bb_beg();
  set_jump_target(condition_jump, current_block);
  second_operand = (SdsNodeCandidate *)conditional[8];
  temporary_copy_second = copy_expression_tree(temporary);
  assignment = make_assignment(51, temporary_copy_second, second_operand);
  add_statement_expression((int)assignment);
  bb_beg();
  set_jump_target(join_jump, current_block);
  add_statement_expression(split_effects);
  return bb_esw(switch_record, temporary);
}
