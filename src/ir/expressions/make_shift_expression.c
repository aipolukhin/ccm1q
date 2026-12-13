/* Promote the value for a left or right shift, then convert the shift count for the
 * target. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader shift_count_type;
extern int __cdecl make_node(char, int, int, int);
extern int __cdecl report_warning_with_value(char *Format, int);
extern char str_shift_amount_should_be_between_0[];
extern int low_bit_masks[34];
extern void __cdecl normalize_constant(SdsExpression *node);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_lshift;
extern char str_op_rshift;
extern int __cdecl make_int_constant(int);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
int __cdecl make_shift_expression(int shift_opcode, SdsTypeHeader *value_operand, SdsTypeHeader *count_operand);

int __cdecl make_shift_expression(int shift_opcode, SdsTypeHeader *value_operand, SdsTypeHeader *count_operand)
{
  SdsTypeHeader promoted_type;
  SdsExpression *count_node;
  SdsExpression *decayed_value;
  SdsExpression *promoted_value;
  SdsExpression *decayed_count;
  SdsExpression *converted_count;

  decayed_value = (SdsExpression *)decay_operand(value_operand);
  decayed_count = (SdsExpression *)decay_operand(count_operand);
  if ( ccm_header_is_integer(&decayed_value->type_header) && ccm_header_is_integer(&decayed_count->type_header) )
  {
    promoted_type.kind_qualifiers = arithmetic_conversion_code(&decayed_value->type_header, &decayed_value->type_header);
    promoted_type.derivation_count = 0;
    promoted_value = backend_convert_expression_type(decayed_value, &promoted_type);
    converted_count = backend_convert_expression_type(decayed_count, &shift_count_type);
    count_node = converted_count;
    if ( promoted_value->opcode != EXPR_CONSTANT
      || (promoted_value->flags & 8) != 0
      || count_node->opcode != EXPR_CONSTANT
      || (count_node->flags & 8) != 0 )
    {
      if ( count_node->opcode != EXPR_CONSTANT || (count_node->flags & 8) != 0 || count_node->value_or_left )
        return make_node(shift_opcode, (int)promoted_value, (int)converted_count, (int)&promoted_type);
      else
        return (int)promoted_value;
    }
    else
    {
      if ( count_node->value_or_left >= 0x20 )
      {
        report_warning_with_value(str_shift_amount_should_be_between_0, 31);
        count_node->value_or_left = (signed int)count_node->value_or_left % 64;
        if ( (count_node->value_or_left & 0x80000000) == 0 )
        {
          if ( (int)count_node->value_or_left > 32 )
            count_node->value_or_left = 32;
        }
        else
        {
          count_node->value_or_left = 0;
        }
      }
      if ( shift_opcode == EXPR_SHIFT_LEFT )
      {
        promoted_value->value_or_left <<= CCM1Q_LOW_U8(count_node->value_or_left);
      }
      else if ( (promoted_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 || (promoted_value->value_or_left & 0x80000000) == 0 )
      {
        promoted_value->value_or_left >>= CCM1Q_LOW_U8(count_node->value_or_left);
      }
      else
      {
        promoted_value->value_or_left = (signed int)promoted_value->value_or_left >> CCM1Q_LOW_U8(count_node->value_or_left);
        promoted_value->value_or_left |= ~low_bit_masks[32 - count_node->value_or_left];
      }
      normalize_constant(promoted_value);
      return (int)promoted_value;
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_lshift + ((&str_op_rshift - &str_op_lshift) & ((shift_opcode == EXPR_SHIFT_LEFT) - 1)));
    return make_int_constant(0);
  }
}
