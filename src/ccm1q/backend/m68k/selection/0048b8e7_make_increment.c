/* 0048b8e7 make_increment (READ: unary tokens 35 (++) and 36 (--): (node, up, post)) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl ispvol(SdsTypeHeaderCandidate *source) __asm__("FUN_00485f64");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern char opt_62 __asm__("DAT_004be6a2");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_operand_for_or[] __asm__("s_invalid_operand_for_++_or_--_004b5018");
extern BOOL __cdecl header_is_scalar(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485cd7");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern int __cdecl cxx_is_class_conditional(const SdsNodeCandidate *) __asm__("FUN_0042c1dd");
SdsNodeCandidate *__cdecl make_increment(SdsNodeCandidate *operand, int increment_up, int postfix) __asm__("FUN_0048b8e7");

SdsNodeCandidate *__cdecl make_increment(SdsNodeCandidate *operand, int increment_up, int postfix)
{
  SdsNodeCandidate *member_address; // eax
  SdsNodeCandidate *address_temporary_copy; // eax
  SdsNodeCandidate *stepped_copy; // eax
  SdsNodeCandidate *saved_temporary_copy; // eax
  SdsNodeCandidate *saved_step_constant; // eax
  SdsNodeCandidate *saved_step_assignment; // eax
  SdsNodeCandidate *save_and_step; // eax
  SdsNodeCandidate *prefix_step_constant; // eax
  SdsNodeCandidate *postfix_step_constant; // [esp-4h] [ebp-40h]
  SdsNodeCandidate *saved_operand_copy; // [esp-4h] [ebp-40h]
  SdsNodeCandidate *save_assignment; // [esp+10h] [ebp-2Ch]
  SdsNodeCandidate *saved_value; // [esp+14h] [ebp-28h]
  SdsNodeCandidate *deferred_step; // [esp+18h] [ebp-24h]
  SdsNodeCandidate *pending_effects; // [esp+1Ch] [ebp-20h]
  SdsNodeCandidate *new_pending_effects; // [esp+1Ch] [ebp-20h]
  SdsNodeCandidate *address_temporary; // [esp+20h] [ebp-1Ch]
  SdsTypeHeaderCandidate *address_operand; // [esp+24h] [ebp-18h]
  SdsNodeCandidate *address_tree; // [esp+24h] [ebp-18h]
  SdsNodeCandidate *address_assignment; // [esp+28h] [ebp-14h]
  char operand_type[8]; // [esp+2Ch] [ebp-10h] BYREF
  SdsTypeHeaderCandidate *type_header; // [esp+34h] [ebp-8h]
  bool volatile_address; // [esp+38h] [ebp-4h]
  SdsNodeCandidate *lvalue; // [esp+44h] [ebp+8h]

  lvalue = decay_operand(operand);
  type_header = &lvalue->type_header;
  if ( header_is_scalar(&lvalue->type_header)
    && !derivation_has_kind16(type_header)
    && (LOBYTE(type_header[1].derivation_index) == 19
     || LOBYTE(type_header[1].derivation_index) == 10
     || opt_50_dialect && (cxx_find_indirection_operand((const SdsNodeCandidate *)lvalue) || cxx_is_class_conditional((const SdsNodeCandidate *)lvalue))) )
  {
    copy_words8(operand_type, type_header);
    if ( lvalue->opcode != 19 && lvalue->opcode != 10 )
    {
      member_address = (SdsNodeCandidate *)cxx_member_address((SdsNodeCandidate *)&lvalue->type_header);
      lvalue = make_indirection(member_address);
    }
    volatile_address = lvalue->opcode == 19
       && (address_operand = (SdsTypeHeaderCandidate *)lvalue->value_or_left_1c, ispvol(address_operand))
       && !has_side_effects((int)address_operand);
    if ( postfix && has_side_effects((int)lvalue) )
    {
      address_tree = (SdsNodeCandidate *)lvalue->value_or_left_1c;
      if ( volatile_address )
      {
        address_assignment = nullptr;
      }
      else
      {
        address_temporary = make_temporary(&address_tree->type_header);
        address_temporary_copy = copy_expression_tree(address_temporary);
        address_assignment = make_assignment(51, address_temporary_copy, address_tree);
        lvalue->value_or_left_1c = (unsigned int)address_temporary;
      }
    }
    else
    {
      address_assignment = nullptr;
    }
    if ( postfix )
    {
      if ( opt_62 )
      {
        saved_value = make_temporary(&lvalue->type_header);
        saved_operand_copy = copy_expression_tree(lvalue);
        saved_temporary_copy = copy_expression_tree(saved_value);
        save_assignment = make_assignment(51, saved_temporary_copy, saved_operand_copy);
        saved_step_constant = make_int_constant(increment_up == 0 ? -1 : 1);
        saved_step_assignment = make_assignment(52, lvalue, saved_step_constant);
        save_and_step = ccm1q_construct_49_50(49, save_assignment, saved_step_assignment);
        lvalue = ccm1q_construct_49_50(49, save_and_step, saved_value);
      }
      else
      {
        postfix_step_constant = make_int_constant(increment_up == 0 ? -1 : 1);
        stepped_copy = copy_expression_tree(lvalue);
        deferred_step = make_assignment(52, stepped_copy, postfix_step_constant);
        pending_effects = (SdsNodeCandidate *)lvalue->pending_effects_10;
        if ( pending_effects )
          new_pending_effects = ccm1q_construct_49_50(49, pending_effects, deferred_step);
        else
          new_pending_effects = deferred_step;
        lvalue->pending_effects_10 = (unsigned int)new_pending_effects;
      }
    }
    else
    {
      prefix_step_constant = make_int_constant(increment_up == 0 ? -1 : 1);
      lvalue = make_assignment(52, lvalue, prefix_step_constant);
    }
    if ( address_assignment )
      return ccm1q_construct_49_50(49, address_assignment, lvalue);
    return lvalue;
  }
  else
  {
    ccm_raw_template_message(str_invalid_operand_for_or);
    return make_int_constant(0);
  }
}
