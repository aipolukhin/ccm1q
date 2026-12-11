/* 004105ea multiply_by_constant (READ: x * c by shifts and additions within the cost options, |c| == 1 gives x or -x) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl backend_type_size_bytes(int) __asm__("FUN_004866cd");
extern __int16 opt_10 __asm__("DAT_004be650");
extern int multiply_method_a __asm__("DAT_004a1cbc");
extern __int16 opt_12 __asm__("DAT_004be652");
extern int multiply_method_b __asm__("DAT_004a1cc0");
extern _DWORD __cdecl make_negate(int) __asm__("FUN_0048b28d");
extern _DWORD __cdecl copy_expression_tree(int) __asm__("FUN_00421931");
extern _DWORD __cdecl copy_words8(_BYTE *, int) __asm__("FUN_004291da");
extern _DWORD __cdecl make_temporary(_BYTE *) __asm__("FUN_00455624");
extern _DWORD __cdecl make_assignment(int, int, int) __asm__("FUN_0040f033");
extern char temporaries_closed __asm__("DAT_004bd6c0");
extern _DWORD __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern _DWORD __cdecl make_int_constant(_DWORD) __asm__("FUN_0045535c");
extern _DWORD __cdecl ccm1q_construct_81_82(int, int, int) __asm__("FUN_0040d1b4");
extern _DWORD __cdecl ccm1q_construct_72(int, int) __asm__("FUN_0040d422");
extern char opt_53 __asm__("DAT_004be693");
extern char opt_54 __asm__("DAT_004be694");
extern int __cdecl effects_of(int a1) __asm__("FUN_0040b97b");
extern _DWORD __cdecl ccm1q_construct_49_50(int, int, int) __asm__("FUN_0040d010");
int __cdecl multiply_by_constant(int constant_node, int operand) __asm__("FUN_004105ea");

int __cdecl multiply_by_constant(int constant_node, int operand)
{
  int result; // eax
  int temporary_copy; // eax
  int add_shift_count; // eax
  int add_operand_copy; // eax
  int final_add_shift; // eax
  int sub_shift_count; // eax
  int sub_operand_copy; // eax
  int negated_operand; // eax
  int final_sub_shift; // eax
  int nothing_subtracted; // [esp+Ch] [ebp-48h]
  _BYTE operand_type[8]; // [esp+10h] [ebp-44h] BYREF
  int operand_temporary; // [esp+18h] [ebp-3Ch]
  int add_terms; // [esp+1Ch] [ebp-38h]
  int term_limit; // [esp+20h] [ebp-34h]
  unsigned int bit; // [esp+24h] [ebp-30h]
  int multiplier; // [esp+28h] [ebp-2Ch]
  int negated_magnitude; // [esp+2Ch] [ebp-28h]
  int bit_position; // [esp+30h] [ebp-24h]
  int top_bit_position; // [esp+34h] [ebp-20h]
  int type_bytes; // [esp+38h] [ebp-1Ch]
  BOOL multiplier_negative; // [esp+3Ch] [ebp-18h]
  int sub_terms; // [esp+40h] [ebp-14h]
  int constant_view; // [esp+44h] [ebp-10h]
  int product; // [esp+48h] [ebp-Ch]
  int pending_shift; // [esp+4Ch] [ebp-8h]
  int magnitude; // [esp+50h] [ebp-4h]
  int operand_effects; // [esp+60h] [ebp+Ch]

  constant_view = constant_node;
  multiplier = *(_DWORD *)(constant_node + 28);
  top_bit_position = 0;
  add_terms = 0;
  sub_terms = 0;
  type_bytes = backend_type_size_bytes(constant_node);
  if ( type_bytes == 4 )
  {
    if ( opt_10 )
    {
      if ( (unsigned __int16)opt_10 == 0xFFFF )
        term_limit = 0;
      else
        term_limit = (unsigned __int16)opt_10;
    }
    else
    {
      term_limit = multiply_method_a;
    }
  }
  else if ( opt_12 )
  {
    if ( (unsigned __int16)opt_12 == 0xFFFF )
      term_limit = 0;
    else
      term_limit = (unsigned __int16)opt_12;
  }
  else
  {
    term_limit = multiply_method_b;
  }
  bit_position = 8 * type_bytes - 1;
  bit = 1 << (8 * type_bytes - 1);
  multiplier_negative = (bit & multiplier) != 0;
  if ( (bit & multiplier) != 0 )
    magnitude = -multiplier;
  else
    magnitude = multiplier;
  negated_magnitude = -magnitude;
  if ( magnitude )
  {
    if ( magnitude == 1 )
    {
      if ( multiplier_negative )
        return make_negate(operand);
      else
        return operand;
    }
    else
    {
      while ( bit )
      {
        if ( (bit & magnitude) != 0 )
        {
          if ( top_bit_position )
            ++add_terms;
          else
            top_bit_position = bit_position;
        }
        if ( top_bit_position && (bit & negated_magnitude) != 0 )
          ++sub_terms;
        bit >>= 1;
        --bit_position;
      }
      product = 0;
      if ( opt_53 || opt_54 || term_limit >= add_terms || term_limit >= sub_terms )
      {
        if ( temporaries_closed
          || !add_terms
          || !sub_terms
          || !has_side_effects(operand)
          && (*(_BYTE *)(operand + 10) != 19 || (backend_opcode_class_flags[*(char *)(*(_DWORD *)(operand + 28) + 10)] & 0x10) != 0)
          && (*(_BYTE *)(operand + 10) == 19 || (backend_opcode_class_flags[*(char *)(operand + 10)] & 0x10) != 0) )
        {
          product = copy_expression_tree(operand);
        }
        else
        {
          copy_words8(operand_type, operand);
          operand_temporary = make_temporary(operand_type);
          temporary_copy = copy_expression_tree(operand_temporary);
          product = make_assignment(51, temporary_copy, operand);
          operand = operand_temporary;
        }
        if ( !opt_53 && (opt_54 || sub_terms < add_terms) )
        {
          bit = 1 << (top_bit_position - 1);
          negated_magnitude = -magnitude;
          pending_shift = 1;
          nothing_subtracted = 1;
          while ( bit )
          {
            ++pending_shift;
            if ( (bit & negated_magnitude) != 0 )
            {
              sub_shift_count = make_int_constant(pending_shift);
              product = ccm1q_construct_81_82(82, product, sub_shift_count);
              sub_operand_copy = copy_expression_tree(operand);
              negated_operand = make_negate(sub_operand_copy);
              product = ccm1q_construct_72(product, negated_operand);
              pending_shift = 0;
              nothing_subtracted = 0;
            }
            bit >>= 1;
          }
          if ( nothing_subtracted )
            --pending_shift;
          if ( pending_shift )
          {
            final_sub_shift = make_int_constant(pending_shift);
            product = ccm1q_construct_81_82(82, product, final_sub_shift);
          }
        }
        else
        {
          pending_shift = 0;
          for ( bit = 1 << (top_bit_position - 1); bit; bit >>= 1 )
          {
            ++pending_shift;
            if ( (bit & magnitude) != 0 )
            {
              add_shift_count = make_int_constant(pending_shift);
              product = ccm1q_construct_81_82(82, product, add_shift_count);
              add_operand_copy = copy_expression_tree(operand);
              product = ccm1q_construct_72(product, add_operand_copy);
              pending_shift = 0;
            }
          }
          if ( pending_shift )
          {
            final_add_shift = make_int_constant(pending_shift);
            product = ccm1q_construct_81_82(82, product, final_add_shift);
          }
        }
        if ( multiplier_negative )
          return make_negate(product);
        else
          return product;
      }
      else
      {
        return product;
      }
    }
  }
  else
  {
    operand_effects = effects_of(operand);
    result = make_int_constant(0);
    if ( operand_effects )
      return ccm1q_construct_49_50(49, operand_effects, result);
  }
  return result;
}
