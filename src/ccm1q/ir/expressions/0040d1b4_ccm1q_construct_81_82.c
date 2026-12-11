/* 0040d1b4. Promote the value for a left or right shift, then convert the shift count for the
 * target. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern int __cdecl make_node(char, int, int, int) __asm__("FUN_0040b6ba");
extern int __cdecl report_warning_with_value(char *Format, int) __asm__("FUN_0048ff50");
extern char str_shift_amount_should_be_between_0[] __asm__("s_shift_amount_should_be_between_0_004a1cd8");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern _UNKNOWN str_op_lshift __asm__("DAT_004a1cd0");
extern _UNKNOWN str_op_rshift __asm__("DAT_004a1cd4");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
int __cdecl ccm1q_construct_81_82(int shift_opcode, SdsTypeHeaderCandidate *value_operand, SdsTypeHeaderCandidate *count_operand) __asm__("FUN_0040d1b4");

int __cdecl ccm1q_construct_81_82(int shift_opcode, SdsTypeHeaderCandidate *value_operand, SdsTypeHeaderCandidate *count_operand)
{
  SdsTypeHeaderCandidate promoted_type; // [esp+10h] [ebp-Ch] BYREF
  SdsNodeCandidate *count_node; // [esp+18h] [ebp-4h]
  SdsNodeCandidate *decayed_value; // [esp+28h] [ebp+Ch]
  SdsNodeCandidate *promoted_value; // [esp+28h] [ebp+Ch]
  SdsNodeCandidate *decayed_count; // [esp+2Ch] [ebp+10h]
  SdsNodeCandidate *converted_count; // [esp+2Ch] [ebp+10h]

  decayed_value = (SdsNodeCandidate *)decay_operand(value_operand);
  decayed_count = (SdsNodeCandidate *)decay_operand(count_operand);
  if ( ccm_header_is_integer(&decayed_value->type_header) && ccm_header_is_integer(&decayed_count->type_header) )
  {
    promoted_type.kind_qualifiers = arithmetic_conversion_code(&decayed_value->type_header, &decayed_value->type_header);
    promoted_type.derivation_count = 0;
    promoted_value = backend_convert_expression_type(decayed_value, &promoted_type);
    converted_count = backend_convert_expression_type(decayed_count, &shift_count_type);
    count_node = converted_count;
    if ( promoted_value->opcode != 8
      || (promoted_value->flags_candidate & 8) != 0
      || count_node->opcode != 8
      || (count_node->flags_candidate & 8) != 0 )
    {
      if ( count_node->opcode != 8 || (count_node->flags_candidate & 8) != 0 || count_node->value_or_left_1c )
        return make_node(shift_opcode, (int)promoted_value, (int)converted_count, (int)&promoted_type);
      else
        return (int)promoted_value;
    }
    else
    {
      if ( count_node->value_or_left_1c >= 0x20 )
      {
        report_warning_with_value(str_shift_amount_should_be_between_0, 31);
        count_node->value_or_left_1c = (signed int)count_node->value_or_left_1c % 64;
        if ( (count_node->value_or_left_1c & 0x80000000) == 0 )
        {
          if ( (int)count_node->value_or_left_1c > 32 )
            count_node->value_or_left_1c = 32;
        }
        else
        {
          count_node->value_or_left_1c = 0;
        }
      }
      if ( shift_opcode == 82 )
      {
        promoted_value->value_or_left_1c <<= LOBYTE(count_node->value_or_left_1c);
      }
      else if ( (promoted_type.kind_qualifiers & 0x20) != 0 || (promoted_value->value_or_left_1c & 0x80000000) == 0 )
      {
        promoted_value->value_or_left_1c >>= LOBYTE(count_node->value_or_left_1c);
      }
      else
      {
        promoted_value->value_or_left_1c = (signed int)promoted_value->value_or_left_1c >> LOBYTE(count_node->value_or_left_1c);
        promoted_value->value_or_left_1c |= ~low_bit_masks[32 - count_node->value_or_left_1c];
      }
      normalize_constant(promoted_value);
      return (int)promoted_value;
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_lshift + ((&str_op_rshift - &str_op_lshift) & ((shift_opcode == 82) - 1)));
    return make_int_constant(0);
  }
}
