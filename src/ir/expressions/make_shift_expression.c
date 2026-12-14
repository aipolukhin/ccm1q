/* Promote the value for a left or right shift, then convert the shift count for the
 * target. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "compiler_operators.h"

int arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader shift_count_type;
int report_warning_with_value(char *Format, int);
extern char str_shift_amount_should_be_between_0[];
extern int low_bit_masks[34];
void normalize_constant(SdsExpression *node);
int report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_lshift;
extern char str_op_rshift;
SdsExpression *make_shift_expression(int shift_opcode, SdsExpression *value_operand,
                                     SdsExpression *count_operand)
{
  SdsTypeHeader promoted_type;
  SdsExpression *count_node;
  SdsExpression *decayed_value;
  SdsExpression *promoted_value;
  SdsExpression *decayed_count;
  SdsExpression *converted_count;

  decayed_value = decay_operand(value_operand);
  decayed_count = decay_operand(count_operand);
  if ( ccm_header_is_integer(&decayed_value->type_header) && ccm_header_is_integer(&decayed_count->type_header) )
  {
    promoted_type.kind_qualifiers = arithmetic_conversion_code(&decayed_value->type_header, &decayed_value->type_header);
    promoted_type.derivation_count = 0;
    promoted_value = backend_convert_expression_type(decayed_value, &promoted_type);
    converted_count = backend_convert_expression_type(decayed_count, &shift_count_type);
    count_node = converted_count;
    if ( promoted_value->opcode != EXPR_CONSTANT
      || (promoted_value->flags & EXPR_STACK_OFFSET) != 0
      || count_node->opcode != EXPR_CONSTANT
      || (count_node->flags & EXPR_STACK_OFFSET) != 0 )
    {
      if ( count_node->opcode != EXPR_CONSTANT || (count_node->flags & EXPR_STACK_OFFSET) != 0 || count_node->constant_word )
        return make_binary_node(shift_opcode, promoted_value, converted_count, &promoted_type);
      else
        return promoted_value;
    }
    else
    {
      if ( count_node->constant_word >= 0x20 )
      {
        report_warning_with_value(str_shift_amount_should_be_between_0, 31);
        count_node->constant_word = (signed int)count_node->constant_word % 64;
        if ( (count_node->constant_word & 0x80000000) == 0 )
        {
          if ( (int)count_node->constant_word > 32 )
            count_node->constant_word = 32;
        }
        else
        {
          count_node->constant_word = 0;
        }
      }
      if ( shift_opcode == EXPR_SHIFT_LEFT )
      {
        promoted_value->constant_word <<= (unsigned char)count_node->constant_word;
      }
      else if ( (promoted_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 || (promoted_value->constant_word & 0x80000000) == 0 )
      {
        promoted_value->constant_word >>= (unsigned char)count_node->constant_word;
      }
      else
      {
        promoted_value->constant_word = (signed int)promoted_value->constant_word >> (unsigned char)count_node->constant_word;
        promoted_value->constant_word |= ~low_bit_masks[32 - count_node->constant_word];
      }
      normalize_constant(promoted_value);
      return promoted_value;
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_lshift + ((&str_op_rshift - &str_op_lshift) & ((shift_opcode == EXPR_SHIFT_LEFT) - 1)));
    return make_int_constant(0);
  }
}
