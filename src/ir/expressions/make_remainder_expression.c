/* Build integer remainder, with a mask for eligible power-of-two divisors. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_divide_by_zero[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern void __cdecl normalize_constant(SdsExpression *node);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_binary_converted(int opcode, SdsExpression *first, SdsExpression *second);
extern int *__cdecl power_of_two(int);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_mod[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
SdsExpression *__cdecl make_remainder_expression(SdsExpression *dividend_operand, SdsExpression *divisor_operand);

SdsExpression *__cdecl make_remainder_expression(SdsExpression *dividend_operand, SdsExpression *divisor_operand)
{
  SdsExpression *zero_constant;
  SdsExpression *converted_zero;
  SdsExpression *low_bits_mask;
  int divisor_value;
  SdsTypeHeader common_type;
  char dividend_type[8];
  int *power_info;
  SdsExpression *divisor_node;
  SdsExpression *dividend;
  SdsExpression *converted_dividend;
  SdsExpression *divisor;
  SdsExpression *converted_divisor;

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
    if ( converted_divisor->opcode != EXPR_CONSTANT || (divisor_node->flags & 8) != 0 )
      goto build_remainder_expression;
    divisor_value = divisor_node->value_or_left;
    if ( !divisor_value )
    {
      ccm_raw_template_message(str_cannot_divide_by_zero);
      return make_int_constant(0);
    }
    if ( divisor_value == 1 )
    {
      zero_constant = make_int_constant(0);
      converted_zero = backend_convert_expression_type(zero_constant, &common_type);
      return make_comma_expression(EXPR_COMMA, converted_dividend, converted_zero);
    }
    if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) == 0 && (dividend_type[0] & 0x20) == 0
      || (power_info = power_of_two(divisor_value), *power_info)
      || power_info[1] )
    {
build_remainder_expression:
      if ( converted_dividend->opcode != EXPR_CONSTANT
        || (converted_dividend->flags & 8) != 0
        || divisor_node->opcode != EXPR_CONSTANT
        || (divisor_node->flags & 8) != 0 )
      {
        return make_node(EXPR_REMAINDER, (unsigned int)converted_dividend, (unsigned int)converted_divisor, &common_type);
      }
      else
      {
        if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
          converted_dividend->value_or_left %= divisor_node->value_or_left;
        else
          converted_dividend->value_or_left = (signed int)converted_dividend->value_or_left
                                         % (signed int)divisor_node->value_or_left;
        normalize_constant(converted_dividend);
        return converted_dividend;
      }
    }
    else
    {
      low_bits_mask = make_typed_constant(power_info[2] - 1, &common_type);
      return make_binary_converted(EXPR_BITWISE_AND, converted_dividend, low_bits_mask);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_mod);
    return make_int_constant(0);
  }
}
