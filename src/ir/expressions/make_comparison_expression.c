/* Build an integer-valued comparison and fold cases that can be decided while
 * preserving operand effects. */
#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern int __cdecl integer_kind_code(SdsTypeHeader *type_header);
extern char __cdecl narrow_comparison_type(unsigned char *, int, int, char);
extern short char_type_width;
extern short short_type_width;
extern short ccm_type_widths[];
extern int __cdecl make_logical_not(unsigned char *);
extern int __cdecl header_is_bit_field(unsigned char *);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_variable_being_compared_to_ou[];
extern char str_unsigned_4[];
extern unsigned int int_type_header[2];
extern SdsExpression *__cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern int __cdecl ccm_compare_fp(int, int);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl nonzero(unsigned int *);
extern SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl report_message_0x12(char *Source);
extern char str_comparing_pointer_to_integer[];
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_types_for_compare[];
extern int __cdecl make_int_constant(int);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern char str_comparing_different_pointer_type[];
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int __cdecl cxx_compare_member_pointers(int comparison, SdsTypeHeader *left_type, SdsExpression **left, SdsTypeHeader *right_type, SdsExpression **right);
SdsExpression *__cdecl make_comparison_expression(int comparison_opcode, SdsExpression *left_operand, SdsExpression *right_operand);

SdsExpression *__cdecl make_comparison_expression(int comparison_opcode, SdsExpression *left_operand, SdsExpression *right_operand)
{
  int right_constant_is_zero;
  SdsExpression *comma_swap_operand;
  SdsExpression *constant_swap_operand;
  SdsTypeHeader right_type;
  int right_integer_kind;
  SdsTypeHeader left_type;
  int left_integer_kind;
  SdsTypeHeader *address_integer_type;
  SdsDerivationEntry *unsigned_right_value;
  SdsExpression *left_node;
  SdsDerivationEntry *right_value;
  unsigned int unsigned_left_value;
  SdsTypeHeader common_type;
  int folded_result;
  int left_value;
  SdsTypeHeader *right_header;

  left_operand = (SdsExpression *)decay_operand(left_operand);
  right_operand = (SdsExpression *)decay_operand(right_operand);
  left_node = left_operand;
  right_header = &right_operand->type_header;
  copy_words8(&left_type, left_operand);
  copy_words8(&right_type, right_header);
  common_type.kind_qualifiers = arithmetic_conversion_code(&left_type, &right_type);
  if ( common_type.kind_qualifiers )
  {
    common_type.derivation_count = 0;
    left_integer_kind = integer_kind_code(&left_type);
    if ( left_integer_kind )
    {
      right_integer_kind = integer_kind_code(&right_type);
      if ( right_integer_kind )
      {
        if ( left_node->opcode == EXPR_CONSTANT || CCM1Q_LOW_U8(right_header[1].derivation_index) == 8 )
        {
          if ( left_node->opcode != EXPR_CONSTANT
            || (left_node->flags & 8) != 0
            || CCM1Q_LOW_U8(right_header[1].derivation_index) == 8 && (*(unsigned short *)&right_header[1].kind_qualifiers & 8) == 0 )
          {
            if ( (left_node->opcode != EXPR_CONSTANT || (left_node->flags & 8) != 0)
              && CCM1Q_LOW_U8(right_header[1].derivation_index) == 8
              && (*(unsigned short *)&right_header[1].kind_qualifiers & 8) == 0 )
            {
              narrow_comparison_type(&common_type, (int)right_header[3].derivation_table, (right_integer_kind & 0x20) == 0, left_integer_kind);
            }
          }
          else
          {
            narrow_comparison_type(&common_type, left_node->value_or_left, (left_integer_kind & 0x20) == 0, right_integer_kind);
          }
        }
        else if ( ((right_integer_kind & 0x20 ^ (unsigned char)left_integer_kind) & 0x20) != 0 )
        {
          if ( char_type_width < short_type_width && (left_integer_kind == 34 || right_integer_kind == 34) && (left_integer_kind == 2 || left_integer_kind == 3 || right_integer_kind == 2 || right_integer_kind == 3) )
            common_type.kind_qualifiers = CCM1Q_TYPE_KIND_SHORT;
        }
        else if ( ccm_type_widths[left_integer_kind & 0xF] <= ccm_type_widths[right_integer_kind & 0xF] )
        {
          common_type.kind_qualifiers = right_integer_kind;
        }
        else
        {
          common_type.kind_qualifiers = left_integer_kind;
        }
      }
    }
    if ( comparison_opcode != EXPR_EQUAL && comparison_opcode != EXPR_NOT_EQUAL )
      goto convert_comparison_operands;
    if ( left_node->opcode == EXPR_CONSTANT && (left_node->flags & 8) == 0 )
    {
      constant_swap_operand = left_operand;
      left_operand = right_operand;
      right_operand = constant_swap_operand;
    }
    right_header = &right_operand->type_header;
    if ( right_operand->opcode == EXPR_CONSTANT
      && (*(unsigned short *)&right_header[1].kind_qualifiers & 8) == 0
      && header_is_bit_field(left_operand)
      && right_header[3].derivation_table == (SdsDerivationEntry *)1
      && backend_type_size_bytes(&left_operand->type_header) == 1 )
    {
      left_operand = (SdsExpression *)make_logical_not(left_operand);
      if ( comparison_opcode == EXPR_EQUAL )
        return (SdsExpression *)make_logical_not(left_operand);
      return left_operand;
    }
    if ( CCM1Q_LOW_U8(right_header[1].derivation_index) == 8
      && (*(unsigned short *)&right_header[1].kind_qualifiers & 8) == 0
      && (!ccm_header_is_integer(right_header)
        ? (right_constant_is_zero = !nonzero(&right_header[3].derivation_table))
        : (right_constant_is_zero = right_header[3].derivation_table == 0),
          right_constant_is_zero) )
    {
      left_operand = (SdsExpression *)make_logical_not(left_operand);
      if ( comparison_opcode == EXPR_NOT_EQUAL )
        return (SdsExpression *)make_logical_not(left_operand);
      return left_operand;
    }
    else
    {
convert_comparison_operands:
      left_operand = backend_convert_expression_type(left_operand, &common_type);
      right_operand = backend_convert_expression_type(right_operand, &common_type);
      left_node = left_operand;
      right_header = &right_operand->type_header;
      if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0
        && (comparison_opcode == EXPR_GREATER && left_node->opcode == EXPR_CONSTANT && (left_node->flags & 8) == 0 && !left_node->value_or_left
         || comparison_opcode == EXPR_LESS
         && CCM1Q_LOW_U8(right_header[1].derivation_index) == 8
         && (*(unsigned short *)&right_header[1].kind_qualifiers & 8) == 0
         && !right_header[3].derivation_table) )
      {
        report_format_0x12(str_variable_being_compared_to_ou, (int)str_unsigned_4);
        if ( comparison_opcode == EXPR_GREATER )
        {
          comma_swap_operand = left_operand;
          left_operand = right_operand;
          right_operand = comma_swap_operand;
        }
        copy_words8(right_operand, int_type_header);
        return make_comma_expression(EXPR_COMMA, left_operand, right_operand);
      }
      else if ( left_node->opcode != EXPR_CONSTANT
             || (left_node->flags & 8) != 0
             || CCM1Q_LOW_U8(right_header[1].derivation_index) != 8
             || (*(unsigned short *)&right_header[1].kind_qualifiers & 8) != 0 )
      {
        return make_node(comparison_opcode, (unsigned int)left_operand, (unsigned int)right_operand, int_type_header);
      }
      else
      {
        if ( ccm_header_is_integer(&common_type) )
        {
          left_value = left_node->value_or_left;
          right_value = right_header[3].derivation_table;
        }
        else
        {
          left_value = ccm_compare_fp((int)&left_node->value_or_left, (int)&right_header[3].derivation_table);
          right_value = 0;
        }
        folded_result = 0;
        if ( comparison_opcode == EXPR_EQUAL || comparison_opcode == EXPR_NOT_EQUAL )
        {
          if ( right_value == (SdsDerivationEntry *)left_value )
            folded_result = 1;
          if ( comparison_opcode == EXPR_NOT_EQUAL )
            folded_result = !folded_result;
        }
        else if ( (common_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
        {
          unsigned_left_value = left_value;
          unsigned_right_value = right_value;
          switch ( comparison_opcode )
          {
            case EXPR_LESS:
              folded_result = (unsigned int)unsigned_right_value > unsigned_left_value;
              break;
            case EXPR_GREATER:
              folded_result = (unsigned int)unsigned_right_value < unsigned_left_value;
              break;
            case EXPR_LESS_EQUAL:
              folded_result = (unsigned int)unsigned_right_value >= unsigned_left_value;
              break;
            case EXPR_GREATER_EQUAL:
              folded_result = (unsigned int)unsigned_right_value <= unsigned_left_value;
              break;
            default:
              break;
          }
        }
        else
        {
          switch ( comparison_opcode )
          {
            case EXPR_LESS:
              folded_result = (int)right_value > left_value;
              break;
            case EXPR_GREATER:
              folded_result = (int)right_value < left_value;
              break;
            case EXPR_LESS_EQUAL:
              folded_result = (int)right_value >= left_value;
              break;
            case EXPR_GREATER_EQUAL:
              folded_result = (int)right_value <= left_value;
              break;
            default:
              break;
          }
        }
        left_node->value_or_left = folded_result;
        copy_words8(left_node, int_type_header);
        return left_operand;
      }
    }
  }
  else if ( compiler_options.dialect && cxx_compare_member_pointers(comparison_opcode, &left_type, &left_operand, &right_type, &right_operand) )
  {
    return left_operand;
  }
  else
  {
    common_type.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
    common_type.derivation_count = 0;
    if ( header_is_pointer(&left_type) )
    {
      address_integer_type = integer_type_like(&left_type, 0);
      copy_words8(&common_type, &left_type);
      left_operand = convert_for_address(left_operand, address_integer_type);
    }
    else if ( ccm_header_is_integer(&left_type) )
    {
      if ( left_node->opcode != EXPR_CONSTANT || (left_node->flags & 8) != 0 || left_node->value_or_left )
        report_message_0x12(str_comparing_pointer_to_integer);
    }
    else
    {
      ccm_raw_template_message(str_invalid_types_for_compare);
      left_operand = (SdsExpression *)make_int_constant(0);
    }
    if ( header_is_pointer(&right_type) )
    {
      address_integer_type = integer_type_like(&right_type, 0);
      if ( common_type.kind_qualifiers && !types_assignable(&common_type, &right_type, 4) )
      {
        if ( (left_node = left_operand, right_header = &right_operand->type_header, comparison_opcode != EXPR_EQUAL) && comparison_opcode != EXPR_NOT_EQUAL
          || (left_type.derivation_count != 1
           || (left_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID
           || left_node->opcode != EXPR_CONSTANT
           || (left_node->flags & 8) != 0
           || left_node->value_or_left)
          && (right_type.derivation_count != 1
           || (right_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID
           || CCM1Q_LOW_U8(right_header[1].derivation_index) != 8
           || (*(unsigned short *)&right_header[1].kind_qualifiers & 8) != 0
           || right_header[3].derivation_table) )
        {
          report_message_0x12(str_comparing_different_pointer_type);
        }
      }
      right_operand = convert_for_address(right_operand, address_integer_type);
    }
    else if ( ccm_header_is_integer(&right_type) )
    {
      right_header = &right_operand->type_header;
      if ( right_operand->opcode != EXPR_CONSTANT || (*(unsigned short *)&right_header[1].kind_qualifiers & 8) != 0 || right_header[3].derivation_table )
        report_message_0x12(str_comparing_pointer_to_integer);
    }
    else
    {
      ccm_raw_template_message(str_invalid_types_for_compare);
      right_operand = (SdsExpression *)make_int_constant(0);
    }
    return (SdsExpression *)make_comparison_expression(comparison_opcode, (int)left_operand, (int)right_operand);
  }
}
