/* 0040eafb. Build integer remainder, with a mask for eligible power-of-two divisors. */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_divide_by_zero[] __asm__("s_cannot_divide_by_zero_004a1c38");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_binary_converted(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c8a4");
extern int *__cdecl power_of_two(int) __asm__("FUN_0048ff80");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_mod[] __asm__("DAT_004a1d44");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
SdsNodeCandidate *__cdecl ccm1q_construct_80(SdsNodeCandidate *dividend_operand, SdsNodeCandidate *divisor_operand) __asm__("FUN_0040eafb");

SdsNodeCandidate *__cdecl ccm1q_construct_80(SdsNodeCandidate *dividend_operand, SdsNodeCandidate *divisor_operand)
{
  SdsNodeCandidate *zero_constant; // eax
  SdsNodeCandidate *converted_zero; // eax
  SdsNodeCandidate *low_bits_mask; // eax
  int divisor_value; // [esp+Ch] [ebp-20h]
  SdsTypeHeaderCandidate common_type; // [esp+14h] [ebp-18h] BYREF
  char dividend_type[8]; // [esp+1Ch] [ebp-10h] BYREF
  int *power_info; // [esp+24h] [ebp-8h]
  SdsNodeCandidate *divisor_node; // [esp+28h] [ebp-4h]
  SdsNodeCandidate *dividend; // [esp+34h] [ebp+8h]
  SdsNodeCandidate *converted_dividend; // [esp+34h] [ebp+8h]
  SdsNodeCandidate *divisor; // [esp+38h] [ebp+Ch]
  SdsNodeCandidate *converted_divisor; // [esp+38h] [ebp+Ch]

  dividend = decay_operand(dividend_operand);
  divisor = decay_operand(divisor_operand);
  if ( ccm_header_is_integer(&dividend->type_header) && ccm_header_is_integer(&divisor->type_header) )
  {
    common_type.kind_qualifiers = arithmetic_conversion_code(&dividend->type_header, &divisor->type_header);
    common_type.derivation_count = 0;
    copy_words8(dividend_type, dividend);
    converted_dividend = backend_convert_expression_type(dividend, &common_type);
    converted_divisor = backend_convert_expression_type(divisor, &common_type);
    divisor_node = converted_divisor;
    if ( converted_divisor->opcode != 8 || (divisor_node->flags_candidate & 8) != 0 )
      goto LABEL_17;
    divisor_value = divisor_node->value_or_left_1c;
    if ( !divisor_value )
    {
      ccm_raw_template_message(str_cannot_divide_by_zero);
      return make_int_constant(0);
    }
    if ( divisor_value == 1 )
    {
      zero_constant = make_int_constant(0);
      converted_zero = backend_convert_expression_type(zero_constant, &common_type);
      return ccm1q_construct_49_50(49, converted_dividend, converted_zero);
    }
    if ( (common_type.kind_qualifiers & 0x20) == 0 && (dividend_type[0] & 0x20) == 0
      || (power_info = power_of_two(divisor_value), *power_info)
      || power_info[1] )
    {
LABEL_17:
      if ( converted_dividend->opcode != 8
        || (converted_dividend->flags_candidate & 8) != 0
        || divisor_node->opcode != 8
        || (divisor_node->flags_candidate & 8) != 0 )
      {
        return make_node(0x50u, (unsigned int)converted_dividend, (unsigned int)converted_divisor, &common_type);
      }
      else
      {
        if ( (common_type.kind_qualifiers & 0x20) != 0 )
          converted_dividend->value_or_left_1c %= divisor_node->value_or_left_1c;
        else
          converted_dividend->value_or_left_1c = (signed int)converted_dividend->value_or_left_1c
                                         % (signed int)divisor_node->value_or_left_1c;
        normalize_constant(converted_dividend);
        return converted_dividend;
      }
    }
    else
    {
      low_bits_mask = make_typed_constant(power_info[2] - 1, &common_type);
      return make_binary_converted(83, converted_dividend, low_bits_mask);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_mod);
    return make_int_constant(0);
  }
}
