/* 004101bc make_conditional (READ: ?: node (condition, then, else)) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern char opt_50_dialect __asm__("DAT_004be690");
extern _DWORD __cdecl types_assignable(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_004871ea");
extern BOOL __cdecl cxx_conditional_operands_are_void(SdsNodeCandidate **left, SdsNodeCandidate **right) __asm__("FUN_0042eeb1");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_different_structure_types_at[] __asm__("s_different_structure_types_at_':'_004a1e38");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern char str_pointers_have_different_types_at[] __asm__("s_pointers_have_different_types_at_004a1e5c");
extern char str_member_pointers_have_different_t[] __asm__("s_member_pointers_have_different_t_004a1e84");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char str_invalid_type_combination_at[] __asm__("s_invalid_type_combination_at_':'_004a1eb0");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl make_logical_not(_BYTE *) __asm__("FUN_0048b62d");
extern int __cdecl make_ternary_node(char, int, int, int, int) __asm__("FUN_0040b717");
SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value) __asm__("FUN_004101bc");

SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value)
{
  _BYTE *negated_condition; // eax
  int swapped_condition; // eax
  SdsNodeCandidate *swapped_first; // [esp-Ch] [ebp-2Ch]
  SdsNodeCandidate *swapped_second; // [esp-8h] [ebp-28h]
  SdsTypeHeaderCandidate target_type; // [esp+10h] [ebp-10h] BYREF
  SdsTypeHeaderCandidate *second_value_type; // [esp+18h] [ebp-8h]
  SdsTypeHeaderCandidate *first_value_type; // [esp+1Ch] [ebp-4h]
  _BYTE *decayed_condition; // [esp+28h] [ebp+8h]
  int tested_condition; // [esp+28h] [ebp+8h]

  decayed_condition = decay_operand(condition);
  first_value = (SdsNodeCandidate *)decay_operand(first_value);
  second_value = (SdsNodeCandidate *)decay_operand(second_value);
  target_type.kind_qualifiers = arithmetic_conversion_code(&first_value->type_header, &second_value->type_header);
  if ( target_type.kind_qualifiers )
  {
    target_type.derivation_count = 0;
    if ( !opt_50_dialect || !types_assignable(first_value, second_value, 16) )
    {
      first_value = backend_convert_expression_type(first_value, &target_type);
      second_value = backend_convert_expression_type(second_value, &target_type);
    }
  }
  else
  {
    first_value_type = &first_value->type_header;
    second_value_type = &second_value->type_header;
    if ( opt_50_dialect )
      cxx_conditional_operands_are_void(&first_value, &second_value);
    if ( !header_is_void(first_value_type) || !header_is_void(second_value_type) )
    {
      if ( type_base_code(first_value_type) == 10 && type_base_code(second_value_type) == 10 )
      {
        if ( !types_assignable(first_value_type, second_value_type, 0) )
        {
          ccm_raw_template_message(str_different_structure_types_at);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
      }
      else if ( header_is_pointer(first_value_type) && header_is_pointer(second_value_type) )
      {
        if ( !types_assignable(first_value_type, second_value_type, 4) )
        {
          ccm_raw_template_message(str_pointers_have_different_types_at);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
      }
      else if ( derivation_has_kind16(first_value_type) && derivation_has_kind16(second_value_type) )
      {
        if ( !types_assignable(first_value_type, second_value_type, 1) )
        {
          ccm_raw_template_message(str_member_pointers_have_different_t);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
      }
      else if ( LOBYTE(first_value_type[1].derivation_index) == 8
             && (*(_WORD *)&first_value_type[1].kind_qualifiers & 8) == 0
             && !first_value_type[3].derivation_table
             && ccm_header_is_integer(first_value_type)
             && header_is_pointer(second_value_type) )
      {
        copy_words8(&target_type, second_value_type);
        first_value = backend_convert_expression_type(first_value, &target_type);
      }
      else
      {
        if ( LOBYTE(second_value_type[1].derivation_index) != 8
          || (*(_WORD *)&second_value_type[1].kind_qualifiers & 8) != 0
          || second_value_type[3].derivation_table
          || !ccm_header_is_integer(second_value_type)
          || !header_is_pointer(first_value_type) )
        {
          ccm_raw_template_message(str_invalid_type_combination_at);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
        copy_words8(&target_type, first_value_type);
        second_value = backend_convert_expression_type(second_value, &target_type);
      }
    }
  }
  negated_condition = (_BYTE *)make_logical_not(decayed_condition);
  tested_condition = make_logical_not(negated_condition);
  if ( *(_BYTE *)(tested_condition + 10) != 8 || (*(_WORD *)(tested_condition + 8) & 8) != 0 )
  {
    copy_words8(&target_type, first_value);
    if ( first_value->opcode == 8 || second_value->opcode != 8 )
    {
      return (SdsNodeCandidate *)make_ternary_node(96, tested_condition, (int)first_value, (int)second_value, (int)&target_type);
    }
    else
    {
      swapped_second = first_value;
      swapped_first = second_value;
      swapped_condition = make_logical_not((_BYTE *)tested_condition);
      return (SdsNodeCandidate *)make_ternary_node(96, swapped_condition, (int)swapped_first, (int)swapped_second, (int)&target_type);
    }
  }
  else if ( *(_DWORD *)(tested_condition + 28) )
  {
    return first_value;
  }
  else
  {
    return second_value;
  }
}
