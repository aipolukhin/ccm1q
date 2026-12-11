/* 00408da0 bb_ebcc (BINARY_PREFIX: strings bb_ebcc - ...) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate *__cdecl append_expression(int, int) __asm__("FUN_00407dff");
extern int current_block __asm__("DAT_004bd66c");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_ebcc_unexpected_side[] __asm__("s_bb_ebcc:_unexpected_side_004a18e4");
extern int bb_beg() __asm__("FUN_00407a5a");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern BOOL __cdecl eval_en(ccm1q_node_candidate *destination) __asm__("FUN_0043dc2b");
extern int __cdecl remove_sides(SdsTypeHeaderCandidate *, SdsNodeCandidate **, int, int) __asm__("FUN_00457e30");
extern int __cdecl hoist_comma_effects(int *, int, int) __asm__("FUN_004593cb");
extern char str_bb_ebcc[] __asm__("s_bb_ebcc_004a1900");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl return_third(int, int, int) __asm__("FUN_00472b37");
extern int __cdecl constant_condition(int, _BYTE *) __asm__("FUN_00421e60");
int __cdecl bb_ebcc(ccm1q_node_candidate *condition) __asm__("FUN_00408da0");

int __cdecl bb_ebcc(ccm1q_node_candidate *condition)
{
  SdsNodeCandidate *temporary_copy; // eax
  SdsNodeCandidate *saved_condition; // eax
  SdsNodeCandidate *operand_temporary_copy; // eax
  SdsNodeCandidate *saved_operand; // eax
  int branch_condition; // eax
  SdsNodeCandidate *negated_operand; // [esp+Ch] [ebp-44h]
  SdsTypeHeaderCandidate condition_type; // [esp+10h] [ebp-40h] BYREF
  SdsNodeCandidate *condition_temporary; // [esp+18h] [ebp-38h]
  int branch_block; // [esp+1Ch] [ebp-34h]
  SdsNodeCandidate *split_off_effects; // [esp+20h] [ebp-30h] BYREF
  _BYTE constant_value[4]; // [esp+24h] [ebp-2Ch] BYREF
  int test_jump; // [esp+2Ch] [ebp-24h]
  int true_block; // [esp+30h] [ebp-20h]
  int then_jump; // [esp+34h] [ebp-1Ch]
  int true_jump; // [esp+38h] [ebp-18h]
  int else_exit; // [esp+3Ch] [ebp-14h]
  int else_jump; // [esp+40h] [ebp-10h]
  SdsNodeCandidate *pending_effects; // [esp+44h] [ebp-Ch]
  ccm1q_u32 comma_tail; // [esp+48h] [ebp-8h]
  int condition_opcode; // [esp+4Ch] [ebp-4h]
  SdsNodeCandidate *hoisted_condition; // [esp+58h] [ebp+8h]

  condition_opcode = (char)condition->opcode_0a;
  if ( condition_opcode == 50 || condition_opcode == 49 )
  {
    pending_effects = (SdsNodeCandidate *)condition->pending_effects_10;
    append_expression(current_block, condition->value_or_left_1c);
    comma_tail = condition->high_or_right_20;
    if ( pending_effects )
    {
      if ( *(_DWORD *)(comma_tail + 16) )
        pending_effects = ccm1q_construct_49_50(49, *(SdsNodeCandidate **)(comma_tail + 16), pending_effects);
      *(_DWORD *)(comma_tail + 16) = pending_effects;
    }
    return bb_ebcc(comma_tail);
  }
  else if ( condition_opcode == 96 || condition_opcode == 97 )
  {
    if ( condition->pending_effects_10 )
      ccm_template_error(str_bb_ebcc_unexpected_side);
    test_jump = bb_ebcc(condition->value_or_left_1c);
    bb_beg();
    else_jump = bb_ebcc(condition->third_or_mode_24);
    bb_beg();
    else_exit = ccm1q_record_existing(current_block);
    bb_beg();
    true_block = current_block;
    true_jump = ccm1q_record_existing(current_block);
    bb_beg();
    set_jump_target(test_jump, current_block);
    then_jump = bb_ebcc(condition->high_or_right_20);
    bb_beg();
    set_jump_target(else_jump, true_block);
    set_jump_target(else_exit, current_block);
    set_jump_target(then_jump, true_block);
    return true_jump;
  }
  else
  {
    split_off_effects = nullptr;
    if ( remove_sides((SdsTypeHeaderCandidate *)condition, &split_off_effects, 4, 0) )
      eval_en(condition);
    hoisted_condition = (SdsNodeCandidate *)hoist_comma_effects(&current_block, (int)condition, 4);
    if ( !hoisted_condition )
      ccm_template_error(str_bb_ebcc);
    if ( constant_condition((int)hoisted_condition, constant_value) )
    {
      if ( split_off_effects )
        append_expression(current_block, (int)split_off_effects);
      if ( constant_value[0] )
        return ccm1q_record_existing(current_block);
      else
        return 0;
    }
    else
    {
      if ( split_off_effects )
      {
        if ( hoisted_condition->opcode == 18 )
        {
          negated_operand = (SdsNodeCandidate *)hoisted_condition->value_or_left_1c;
          copy_words8(&condition_type, negated_operand);
          condition_temporary = make_temporary(&condition_type);
          operand_temporary_copy = copy_expression_tree(condition_temporary);
          saved_operand = make_assignment(51, operand_temporary_copy, negated_operand);
          append_expression(current_block, (int)saved_operand);
          append_expression(current_block, (int)split_off_effects);
          hoisted_condition->value_or_left_1c = (unsigned int)condition_temporary;
        }
        else
        {
          copy_words8(&condition_type, hoisted_condition);
          condition_temporary = make_temporary(&condition_type);
          temporary_copy = copy_expression_tree(condition_temporary);
          saved_condition = make_assignment(51, temporary_copy, hoisted_condition);
          append_expression(current_block, (int)saved_condition);
          append_expression(current_block, (int)split_off_effects);
          hoisted_condition = condition_temporary;
        }
      }
      branch_block = current_block;
      *(_BYTE *)(current_block + 36) = 3;
      branch_condition = return_third(current_block, 0, (int)hoisted_condition);
      *(_DWORD *)(branch_block + 48) = branch_condition;
      *(_DWORD *)(branch_block + 4) |= 8u;
      return current_block;
    }
  }
}
