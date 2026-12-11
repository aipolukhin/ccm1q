/* 00409379 bb_esw (BINARY_PREFIX: strings bb_esw - ...) */
#include "ccm1q_raw.h"
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsCompilerActionCandidate *__cdecl append_expression(int, int) __asm__("FUN_00407dff");
extern int current_block __asm__("DAT_004bd66c");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl is_simple_address(int a1) __asm__("FUN_00407c69");
extern _DWORD __cdecl ccm1q_construct_49_50(int, int, int) __asm__("FUN_0040d010");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_esw_unexpected_side[] __asm__("s_bb_esw:_unexpected_side_004a1924");
extern _DWORD __cdecl bb_esw_conditional(int, SdsNodeCandidate *, int) __asm__("FUN_00409669");
extern _DWORD __cdecl eval_en(SdsNodeCandidate *) __asm__("FUN_0043dc2b");
extern int __cdecl remove_sides(SdsTypeHeaderCandidate *, _DWORD *, int, int) __asm__("FUN_00457e30");
extern _DWORD __cdecl hoist_comma_effects(int *, SdsNodeCandidate *, int) __asm__("FUN_004593cb");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern _DWORD __cdecl make_assignment(int, _WORD *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl return_third(int, int, int) __asm__("FUN_00472b37");
_DWORD *__cdecl bb_esw(int switch_record, SdsNodeCandidate *selector) __asm__("FUN_00409379");

_DWORD *__cdecl bb_esw(int switch_record, SdsNodeCandidate *selector)
{
  _DWORD *exit_result; // eax
  _WORD *temporary_copy; // eax
  int saved_with_effects; // eax
  int branch_value; // eax
  SdsNodeCandidate *address_copy; // [esp+Ch] [ebp-2Ch]
  SdsTypeHeaderCandidate value_type; // [esp+10h] [ebp-28h] BYREF
  int saved_value; // [esp+18h] [ebp-20h]
  SdsNodeCandidate *value_temporary; // [esp+1Ch] [ebp-1Ch]
  unsigned int pending_effects; // [esp+20h] [ebp-18h]
  unsigned int comma_tail; // [esp+24h] [ebp-14h]
  SdsNodeCandidate *operand_copy; // [esp+28h] [ebp-10h]
  int value_opcode; // [esp+2Ch] [ebp-Ch]
  _DWORD *exit_block; // [esp+30h] [ebp-8h]
  int split_off_effects; // [esp+34h] [ebp-4h] BYREF

  split_off_effects = 0;
  if ( selector )
  {
    value_opcode = (char)selector->opcode;
    if ( (backend_opcode_class_flags[value_opcode] & 0x84) != 0 && is_simple_address(selector->value_or_left_1c) )
    {
      operand_copy = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)selector->value_or_left_1c);
      append_expression(current_block, (int)selector);
      selector = operand_copy;
      value_opcode = (char)operand_copy->opcode;
    }
    if ( value_opcode == 50 || value_opcode == 49 )
    {
      pending_effects = selector->pending_effects_10;
      append_expression(current_block, selector->value_or_left_1c);
      comma_tail = selector->value_hi_or_right_20;
      if ( pending_effects )
      {
        if ( *(_DWORD *)(comma_tail + 16) )
          pending_effects = ccm1q_construct_49_50(49, *(_DWORD *)(comma_tail + 16), pending_effects);
        *(_DWORD *)(comma_tail + 16) = pending_effects;
      }
      return (_DWORD *)bb_esw(switch_record, comma_tail);
    }
    if ( value_opcode == 96 || value_opcode == 97 )
    {
      if ( selector->pending_effects_10 )
        ccm_template_error(str_bb_esw_unexpected_side);
      return (_DWORD *)bb_esw_conditional(switch_record, selector, split_off_effects);
    }
    if ( remove_sides(&selector->type_header, &split_off_effects, 4, 0) )
      eval_en(selector);
    selector = (SdsNodeCandidate *)hoist_comma_effects(&current_block, selector, 4);
    if ( selector )
    {
      value_opcode = (char)selector->opcode;
      if ( value_opcode == 96 || value_opcode == 97 )
        return (_DWORD *)bb_esw_conditional(switch_record, selector, split_off_effects);
    }
  }
  if ( split_off_effects )
  {
    copy_words8(&value_type, selector);
    value_temporary = (SdsNodeCandidate *)make_temporary(&value_type);
    temporary_copy = copy_expression_tree(value_temporary);
    saved_value = make_assignment(51, temporary_copy, selector);
    saved_with_effects = ccm1q_construct_49_50(49, saved_value, split_off_effects);
    append_expression(current_block, saved_with_effects);
    selector = value_temporary;
  }
  if ( selector && (backend_opcode_class_flags[(char)selector->opcode] & 0x84) != 0 && is_simple_address(selector->value_or_left_1c) )
  {
    address_copy = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)selector->value_or_left_1c);
    append_expression(current_block, (int)selector);
    selector = address_copy;
  }
  exit_block = (_DWORD *)current_block;
  *(_BYTE *)(current_block + 36) = 5;
  branch_value = return_third(current_block, 0, (int)selector);
  exit_block[12] = branch_value;
  exit_block[13] = switch_record;
  exit_block[1] |= 8u;
  exit_result = exit_block;
  exit_block[10] = 0;
  return exit_result;
}
