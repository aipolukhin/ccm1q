/* Build division and use a shift sequence for eligible power-of-two divisors. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"

int arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
int nonzero(unsigned int *);
int ccm_divide_fp(unsigned int *, int, int);
void normalize_constant(SdsExpression *node);
int ccm_raw_template_message(char *Source);
extern char str_cannot_divide_by_zero[];
int *power_of_two(int);
int report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_div[];
SdsExpression *make_division_expression(SdsExpression *dividend_operand, SdsExpression *divisor_operand, int exact_division)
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
    copy_type_header(dividend_type, dividend);
    converted_dividend = backend_convert_expression_type(dividend, &common_type);
    converted_divisor = backend_convert_expression_type(divisor, &common_type);
    divisor_node = converted_divisor;
    if ( converted_dividend->opcode == EXPR_CONSTANT && (converted_dividend->flags & 8) == 0 && divisor_node->opcode == EXPR_CONSTANT && (divisor_node->flags & 8) == 0 )
    {
      if ( ccm_header_is_integer(&common_type) )
      {
        if ( !divisor_node->constant_word )
          goto report_division_by_zero;
        if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
          converted_dividend->constant_word /= divisor_node->constant_word;
        else
          converted_dividend->constant_word = (signed int)converted_dividend->constant_word / (int)divisor_node->constant_word;
      }
      else
      {
        if ( !nonzero(divisor_node->constant_words) )
          goto report_division_by_zero;
        ccm_divide_fp(converted_dividend->constant_words, (int)converted_dividend->constant_words, (int)divisor_node->constant_words);
      }
      normalize_constant(converted_dividend);
      return converted_dividend;
    }
    if ( divisor_node->opcode == EXPR_CONSTANT && (divisor_node->flags & 8) == 0 )
    {
      if ( ccm_header_is_integer(&common_type) )
      {
        divisor_value = divisor_node->constant_word;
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
      else if ( !nonzero(divisor_node->constant_words) )
      {
        goto report_division_by_zero;
      }
    }
    return make_binary_node(EXPR_DIVIDE, converted_dividend, converted_divisor, &common_type);
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_div);
    return make_int_constant(0);
  }
}
