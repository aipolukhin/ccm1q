/* Build division and use a shift sequence for eligible power-of-two divisors. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl nonzero(unsigned int *);
extern int __cdecl ccm_divide_fp(unsigned int *, int, int);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern void __cdecl normalize_constant(SdsExpression *node);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_divide_by_zero[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern int *__cdecl power_of_two(int);
extern SdsExpression *__cdecl make_shift_expression(int, SdsExpression *type_header, SdsExpression *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_div[];
SdsExpression *__cdecl make_division_expression(SdsExpression *dividend_operand, SdsExpression *divisor_operand, int exact_division);

SdsExpression *__cdecl make_division_expression(SdsExpression *dividend_operand, SdsExpression *divisor_operand, int exact_division)
{
  SdsExpression *shift_count;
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
  common_type.kind_qualifiers = arithmetic_conversion_code(&dividend->type_header, &divisor->type_header);
  if ( common_type.kind_qualifiers )
  {
    common_type.derivation_count = 0;
    copy_words8(dividend_type, dividend);
    converted_dividend = backend_convert_expression_type(dividend, &common_type);
    converted_divisor = backend_convert_expression_type(divisor, &common_type);
    divisor_node = converted_divisor;
    if ( converted_dividend->opcode == EXPR_CONSTANT && (converted_dividend->flags & 8) == 0 && divisor_node->opcode == EXPR_CONSTANT && (divisor_node->flags & 8) == 0 )
    {
      if ( ccm_header_is_integer(&common_type) )
      {
        if ( !divisor_node->value_or_left )
          goto report_division_by_zero;
        if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
          converted_dividend->value_or_left /= divisor_node->value_or_left;
        else
          converted_dividend->value_or_left = (signed int)converted_dividend->value_or_left / (int)divisor_node->value_or_left;
      }
      else
      {
        if ( !nonzero(&divisor_node->value_or_left) )
          goto report_division_by_zero;
        ccm_divide_fp(&converted_dividend->value_or_left, (int)&converted_dividend->value_or_left, (int)&divisor_node->value_or_left);
      }
      normalize_constant(converted_dividend);
      return converted_dividend;
    }
    if ( divisor_node->opcode == EXPR_CONSTANT && (divisor_node->flags & 8) == 0 )
    {
      if ( ccm_header_is_integer(&common_type) )
      {
        divisor_value = divisor_node->value_or_left;
        if ( !divisor_value )
        {
report_division_by_zero:
          ccm_raw_template_message(str_cannot_divide_by_zero);
          return make_int_constant(0);
        }
        if ( divisor_value == 1 )
          return converted_dividend;
        if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 || (dividend_type[0] & 0x20) != 0 || exact_division )
        {
          power_info = power_of_two(divisor_value);
          if ( !*power_info && !power_info[1] )
          {
            shift_count = make_int_constant(power_info[3]);
            return make_shift_expression(EXPR_SHIFT_RIGHT, converted_dividend, shift_count);
          }
        }
      }
      else if ( !nonzero(&divisor_node->value_or_left) )
      {
        goto report_division_by_zero;
      }
    }
    return make_node(EXPR_DIVIDE, (unsigned int)converted_dividend, (unsigned int)converted_divisor, &common_type);
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_div);
    return make_int_constant(0);
  }
}
