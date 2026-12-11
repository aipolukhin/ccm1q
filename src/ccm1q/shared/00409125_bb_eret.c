/* 00409125 bb_eret (BINARY_PREFIX: strings bb_eret - ...) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl return_third(int, int, int) __asm__("FUN_00472b37");
extern SdsCompilerActionCandidate *__cdecl append_expression(int, int) __asm__("FUN_00407dff");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern BOOL __cdecl eval_en(ccm1q_node_candidate *destination) __asm__("FUN_0043dc2b");
extern int __cdecl remove_sides(SdsTypeHeaderCandidate *, SdsNodeCandidate **, int, int) __asm__("FUN_00457e30");
extern int __cdecl hoist_comma_effects(int *, int, int) __asm__("FUN_004593cb");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_eret_unexpected_side[] __asm__("s_bb_eret:_unexpected_side_004a1908");
extern int __cdecl bb_ebcc(ccm1q_node_candidate *a1) __asm__("FUN_00408da0");
extern int bb_beg() __asm__("FUN_00407a5a");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
int __cdecl bb_eret(SdsNodeCandidate *return_value) __asm__("FUN_00409125");

int __cdecl bb_eret(SdsNodeCandidate *return_value)
{
  SdsNodeCandidate *temporary_copy; // eax
  SdsNodeCandidate *value_temporary; // [esp+Ch] [ebp-1Ch]
  int false_jump; // [esp+10h] [ebp-18h]
  SdsNodeCandidate *pending_effects; // [esp+14h] [ebp-14h]
  unsigned int comma_tail; // [esp+18h] [ebp-10h]
  int value_opcode; // [esp+1Ch] [ebp-Ch]
  int return_block; // [esp+20h] [ebp-8h]
  SdsNodeCandidate *split_off_effects; // [esp+24h] [ebp-4h] BYREF
  SdsNodeCandidate *saved_value; // [esp+30h] [ebp+8h]

  split_off_effects = nullptr;
  if ( !return_value )
  {
LABEL_17:
    if ( split_off_effects )
    {
      value_temporary = make_temporary(&return_value->type_header);
      temporary_copy = copy_expression_tree(value_temporary);
      saved_value = make_assignment(51, temporary_copy, return_value);
      add_statement_expression((int)saved_value);
      add_statement_expression((int)split_off_effects);
      return_block = current_block;
      *(_BYTE *)(current_block + 36) = 4;
      *(_DWORD *)(return_block + 48) = return_third(current_block, 0, (int)value_temporary);
    }
    else
    {
      return_block = current_block;
      *(_BYTE *)(current_block + 36) = 4;
      *(_DWORD *)(return_block + 48) = return_third(current_block, 0, (int)return_value);
    }
    *(_DWORD *)(return_block + 4) |= 8u;
    return return_block;
  }
  value_opcode = (char)return_value->opcode;
  if ( value_opcode == 50 || value_opcode == 49 )
  {
    pending_effects = (SdsNodeCandidate *)return_value->pending_effects_10;
    append_expression(current_block, return_value->value_or_left_1c);
    comma_tail = return_value->value_hi_or_right_20;
    if ( pending_effects )
    {
      if ( *(_DWORD *)(comma_tail + 16) )
        pending_effects = ccm1q_construct_49_50(49, *(SdsNodeCandidate **)(comma_tail + 16), pending_effects);
      *(_DWORD *)(comma_tail + 16) = pending_effects;
    }
    return bb_eret((SdsNodeCandidate *)comma_tail);
  }
  if ( value_opcode != 96 && value_opcode != 97 )
  {
    if ( remove_sides(&return_value->type_header, &split_off_effects, 4, 0) )
      eval_en((ccm1q_node_candidate *)return_value);
    return_value = (SdsNodeCandidate *)hoist_comma_effects(&current_block, (int)return_value, 4);
    goto LABEL_17;
  }
  if ( return_value->pending_effects_10 )
    ccm_template_error(str_bb_eret_unexpected_side);
  false_jump = bb_ebcc((ccm1q_node_candidate *)return_value->value_or_left_1c);
  bb_beg();
  bb_eret((SdsNodeCandidate *)return_value->flags_or_third_24);
  bb_beg();
  set_jump_target(false_jump, current_block);
  return bb_eret((SdsNodeCandidate *)return_value->value_hi_or_right_20);
}
