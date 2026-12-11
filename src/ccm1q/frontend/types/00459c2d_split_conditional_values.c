/* 00459c2d split_conditional_values (READ: comma and ?: values split into blocks (bbl_split, bbl_ebcc, temporaries)) */
#include "ccm1q_raw.h"
extern int __cdecl bbl_split(int, int) __asm__("FUN_0040b2ca");
extern int __cdecl bbl_aexp(int, int) __asm__("FUN_0040b58a");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern int __cdecl bbl_ebcc(int, int, _DWORD *) __asm__("FUN_0040b42d");
extern int __cdecl bbl_beg(int) __asm__("FUN_0040b50f");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl make_address_node(SdsTypeHeaderCandidate *source) __asm__("FUN_0048ae42");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
SdsNodeCandidate *__cdecl split_conditional_values(int *block_slot, int split_item, int tree_node, int parent_opcode, _DWORD *changed_flags) __asm__("FUN_00459c2d");

SdsNodeCandidate *__cdecl split_conditional_values(int *block_slot, int split_item, int tree_node, int parent_opcode, _DWORD *changed_flags)
{
  SdsNodeCandidate *negated_test; // eax
  int then_type_class; // eax
  SdsNodeCandidate *then_copy_store; // eax
  SdsNodeCandidate *then_result_copy; // eax
  SdsNodeCandidate *then_result_store; // eax
  SdsNodeCandidate *then_plain_copy; // eax
  SdsNodeCandidate *then_plain_store; // eax
  int else_type_class; // eax
  SdsNodeCandidate *else_copy_store; // eax
  SdsNodeCandidate *else_result_target; // eax
  SdsNodeCandidate *else_result_store; // eax
  SdsNodeCandidate *then_copy_value; // [esp-4h] [ebp-B0h]
  SdsNodeCandidate *then_pointer_value; // [esp-4h] [ebp-B0h]
  SdsNodeCandidate *then_plain_value; // [esp-4h] [ebp-B0h]
  SdsNodeCandidate *else_copy_value; // [esp-4h] [ebp-B0h]
  SdsNodeCandidate *else_assigned_value; // [esp-4h] [ebp-B0h]
  unsigned int else_value_symbol; // [esp+1Ch] [ebp-90h]
  unsigned int else_copy_symbol; // [esp+20h] [ebp-8Ch]
  SdsNodeCandidate *else_copy_temporary; // [esp+24h] [ebp-88h]
  SdsNodeCandidate *else_copy_variable; // [esp+28h] [ebp-84h]
  SdsTypeHeaderCandidate else_pointer_type; // [esp+30h] [ebp-7Ch] BYREF
  SdsNodeCandidate *else_result_copy; // [esp+38h] [ebp-74h]
  int else_needs_memory; // [esp+3Ch] [ebp-70h] BYREF
  unsigned int then_value_symbol; // [esp+40h] [ebp-6Ch]
  unsigned int then_copy_symbol; // [esp+44h] [ebp-68h]
  SdsNodeCandidate *then_copy_temporary; // [esp+48h] [ebp-64h]
  SdsNodeCandidate *then_copy_variable; // [esp+4Ch] [ebp-60h]
  int then_opcode; // [esp+50h] [ebp-5Ch]
  SdsTypeHeaderCandidate pointer_type; // [esp+54h] [ebp-58h] BYREF
  int requires_nonregister_path; // [esp+5Ch] [ebp-50h] BYREF
  int test_branch_block; // [esp+60h] [ebp-4Ch]
  int then_block; // [esp+64h] [ebp-48h]
  SdsTypeHeaderCandidate value_type; // [esp+68h] [ebp-44h] BYREF
  int else_block; // [esp+70h] [ebp-3Ch]
  int conditional_node; // [esp+74h] [ebp-38h]
  SdsNodeCandidate *else_value; // [esp+78h] [ebp-34h]
  SdsNodeCandidate *then_value; // [esp+7Ch] [ebp-30h]
  int after_block; // [esp+80h] [ebp-2Ch]
  int continuation_block; // [esp+84h] [ebp-28h]
  int then_end_block; // [esp+88h] [ebp-24h]
  SdsNodeCandidate *result_temporary; // [esp+8Ch] [ebp-20h]
  int via_pointer; // [esp+90h] [ebp-1Ch]
  _DWORD comma_type[2]; // [esp+94h] [ebp-18h] BYREF
  _DWORD *comma_right; // [esp+9Ch] [ebp-10h]
  int comma_tail_block; // [esp+A0h] [ebp-Ch]
  int test_false_block; // [esp+A4h] [ebp-8h] BYREF
  int tree_opcode; // [esp+A8h] [ebp-4h]

  tree_opcode = *(char *)(tree_node + 10);
  if ( tree_opcode == 49 )
  {
    *changed_flags |= 1u;
    comma_tail_block = bbl_split(*block_slot, split_item);
    bbl_aexp(*block_slot, *(_DWORD *)(tree_node + 28));
    *block_slot = comma_tail_block;
    copy_words8(comma_type, (_DWORD *)tree_node);
    comma_right = *(_DWORD **)(tree_node + 32);
    if ( !header_is_void(comma_type) )
      copy_words8(comma_right, comma_type);
    return split_conditional_values(block_slot, split_item, (int)comma_right, tree_opcode, changed_flags);
  }
  else if ( tree_opcode != 96 && tree_opcode != 97 || parent_opcode == 4 || parent_opcode == 33 )
  {
    if ( (backend_opcode_class_flags[tree_opcode] & 0x10) != 0 )
    {
      return (SdsNodeCandidate *)tree_node;
    }
    else if ( (backend_opcode_class_flags[tree_opcode] & 0x20) != 0 )
    {
      if ( tree_opcode != 33 || (*(_WORD *)(tree_node + 8) & 0x40) == 0 )
        *(_DWORD *)(tree_node + 28) = split_conditional_values(block_slot, split_item, *(_DWORD *)(tree_node + 28), tree_opcode, changed_flags);
      return (SdsNodeCandidate *)tree_node;
    }
    else
    {
      if ( (backend_opcode_class_flags[tree_opcode] & 0x40) != 0 )
      {
        *(_DWORD *)(tree_node + 28) = split_conditional_values(block_slot, split_item, *(_DWORD *)(tree_node + 28), tree_opcode, changed_flags);
        *(_DWORD *)(tree_node + 32) = split_conditional_values(block_slot, split_item, *(_DWORD *)(tree_node + 32), tree_opcode, changed_flags);
      }
      return (SdsNodeCandidate *)tree_node;
    }
  }
  else
  {
    *changed_flags |= 1u;
    continuation_block = bbl_split(*block_slot, split_item);
    conditional_node = tree_node;
    negated_test = make_logical_not(*(SdsNodeCandidate **)(tree_node + 28));
    test_branch_block = bbl_ebcc(*block_slot, (int)negated_test, &test_false_block);
    then_block = bbl_beg(test_false_block);
    then_value = *(SdsNodeCandidate **)(tree_node + 32);
    via_pointer = 0;
    if ( !then_value || header_is_void(then_value) )
    {
      result_temporary = nullptr;
      then_block = bbl_aexp(then_block, (int)then_value);
    }
    else
    {
      copy_words8(&value_type, then_value);
      then_type_class = backend_type_class(&value_type);
      backend_select_result_rule(then_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        via_pointer = 1;
        make_pointer_type(&value_type, &pointer_type);
        result_temporary = make_temporary(&pointer_type);
        if ( then_value->opcode == 19 )
        {
          then_value = (SdsNodeCandidate *)then_value->value_or_left_1c;
          copy_words8(then_value, &pointer_type);
        }
        else
        {
          then_opcode = (char)then_value->opcode;
          if ( (backend_opcode_class_flags[then_opcode] & 0x10) != 0 )
          {
            then_value = make_address_node(&then_value->type_header);
          }
          else
          {
            then_copy_temporary = make_temporary(&value_type);
            then_copy_value = then_value;
            then_copy_store = copy_expression_tree(then_copy_temporary);
            then_value = make_assignment(51, then_copy_store, then_copy_value);
            then_copy_variable = (SdsNodeCandidate *)then_copy_temporary->value_or_left_1c;
            if ( then_copy_variable->opcode == 9 )
            {
              then_copy_symbol = then_copy_variable->value_or_left_1c;
              *(_DWORD *)(then_copy_symbol + 8) &= ~0x800u;
              *(_DWORD *)(then_copy_symbol + 8) |= 0x400u;
            }
            copy_words8(then_copy_variable, &pointer_type);
            then_value = ccm1q_construct_49_50(49, then_value, then_copy_variable);
          }
        }
        if ( then_value->opcode == 9 )
        {
          then_value_symbol = then_value->value_or_left_1c;
          *(_DWORD *)(then_value_symbol + 8) &= ~0x800u;
          *(_DWORD *)(then_value_symbol + 8) |= 0x400u;
        }
        then_pointer_value = then_value;
        then_result_copy = copy_expression_tree(result_temporary);
        then_result_store = make_assignment(51, then_result_copy, then_pointer_value);
        then_block = bbl_aexp(then_block, (int)then_result_store);
      }
      else
      {
        result_temporary = make_temporary(&value_type);
        then_plain_value = then_value;
        then_plain_copy = copy_expression_tree(result_temporary);
        then_plain_store = make_assignment(51, then_plain_copy, then_plain_value);
        then_block = bbl_aexp(then_block, (int)then_plain_store);
      }
    }
    then_end_block = ccm1q_record_existing(then_block);
    else_block = bbl_beg(then_end_block);
    set_jump_target(test_branch_block, else_block);
    else_value = *(SdsNodeCandidate **)(tree_node + 36);
    if ( !else_value || header_is_void(else_value) )
    {
      else_block = bbl_aexp(else_block, (int)else_value);
    }
    else
    {
      copy_words8(&value_type, else_value);
      else_type_class = backend_type_class(&value_type);
      backend_select_result_rule(else_type_class, &else_needs_memory);
      if ( else_needs_memory )
      {
        via_pointer = 1;
        make_pointer_type(&value_type, &else_pointer_type);
        if ( !result_temporary )
          result_temporary = make_temporary(&else_pointer_type);
        else_result_copy = copy_expression_tree(result_temporary);
        copy_words8(else_result_copy, &else_pointer_type);
        if ( else_value->opcode == 19 )
        {
          else_value = (SdsNodeCandidate *)else_value->value_or_left_1c;
          copy_words8(else_value, &else_pointer_type);
        }
        else if ( (backend_opcode_class_flags[(char)else_value->opcode] & 0x10) != 0 )
        {
          else_value = make_address_node(&else_value->type_header);
        }
        else
        {
          else_copy_temporary = make_temporary(&value_type);
          else_copy_value = else_value;
          else_copy_store = copy_expression_tree(else_copy_temporary);
          else_value = make_assignment(51, else_copy_store, else_copy_value);
          else_copy_variable = (SdsNodeCandidate *)else_copy_temporary->value_or_left_1c;
          if ( else_copy_variable->opcode == 9 )
          {
            else_copy_symbol = else_copy_variable->value_or_left_1c;
            *(_DWORD *)(else_copy_symbol + 8) &= ~0x800u;
            *(_DWORD *)(else_copy_symbol + 8) |= 0x400u;
          }
          copy_words8(else_copy_variable, &else_pointer_type);
          else_value = ccm1q_construct_49_50(49, else_value, else_copy_variable);
        }
        if ( else_value->opcode == 9 )
        {
          else_value_symbol = else_value->value_or_left_1c;
          *(_DWORD *)(else_value_symbol + 8) &= ~0x800u;
          *(_DWORD *)(else_value_symbol + 8) |= 0x400u;
        }
      }
      else
      {
        if ( !result_temporary )
          result_temporary = make_temporary(&value_type);
        else_result_copy = copy_expression_tree(result_temporary);
        copy_words8(else_result_copy, &value_type);
      }
      else_assigned_value = else_value;
      else_result_target = copy_expression_tree(else_result_copy);
      else_result_store = make_assignment(51, else_result_target, else_assigned_value);
      else_block = bbl_aexp(else_block, (int)else_result_store);
    }
    after_block = bbl_beg(else_block);
    set_jump_target(then_end_block, after_block);
    *block_slot = continuation_block;
    if ( via_pointer )
      return make_indirection(result_temporary);
    else
      return result_temporary;
  }
}
