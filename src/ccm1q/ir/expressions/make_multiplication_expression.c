/* Build multiplication after conversion and select a narrow or constant form when the
 * operands allow it. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl decay_operand(int);
extern unsigned int __cdecl arithmetic_conversion_code(int, int);
extern unsigned int __cdecl backend_convert_expression_type(int, unsigned char *);
extern unsigned int __cdecl multiply_by_constant(int, int);
extern unsigned int __cdecl ccm_header_is_integer(unsigned char *);
extern char *mul_bytes_rules;
extern char *mul_words_rules;
extern short ccm_type_widths[];
extern unsigned int __cdecl integer_kind_code(int);
extern unsigned int __cdecl fits_kind(unsigned int, int, bool);
extern int integer_kind_list[5];
extern int __cdecl make_node(char, int, int, int);
extern int __cdecl make_binary_converted(int, int, int);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_mul[];
extern unsigned int __cdecl make_int_constant(unsigned int);
int __cdecl make_multiplication_expression(int left_operand, int right_operand);

int __cdecl make_multiplication_expression(int left_operand, int right_operand)
{
  int converted_right_constant;
  int converted_left_constant;
  int narrow_left;
  int converted_left;
  int narrow_right;
  int converted_left_variable;
  int converted_right_variable;
  int converted_right;
  int kind_index;
  unsigned char half_type[8];
  int right_kind;
  int right_width;
  int left_kind;
  int unsigned_bit;
  int left_width;
  int product_by_left_constant;
  int product_by_right_constant;
  int left_node;
  unsigned char common_type[8];
  int half_width;
  int right_node;
  int decayed_left;
  int decayed_right;

  decayed_left = decay_operand(left_operand);
  decayed_right = decay_operand(right_operand);
  right_node = decayed_right;
  left_node = decayed_left;
  common_type[0] = arithmetic_conversion_code(decayed_left, decayed_right);
  if ( common_type[0] )
  {
    common_type[1] = 0;
    if ( ccm_header_is_integer(common_type) )
    {
      if ( *(unsigned char *)(right_node + 10) != 8
        || (*(unsigned short *)(right_node + 8) & 8) != 0
        || *(unsigned char *)(left_node + 10) == 8 && (*(unsigned short *)(left_node + 8) & 8) == 0 )
      {
        if ( *(unsigned char *)(left_node + 10) == 8
          && (*(unsigned short *)(left_node + 8) & 8) == 0
          && (*(unsigned char *)(right_node + 10) != 8 || (*(unsigned short *)(right_node + 8) & 8) != 0) )
        {
          converted_right_variable = backend_convert_expression_type(decayed_right, common_type);
          converted_left_constant = backend_convert_expression_type(decayed_left, common_type);
          product_by_left_constant = multiply_by_constant(converted_left_constant, converted_right_variable);
          if ( product_by_left_constant )
            return product_by_left_constant;
        }
      }
      else
      {
        converted_left_variable = backend_convert_expression_type(decayed_left, common_type);
        converted_right_constant = backend_convert_expression_type(decayed_right, common_type);
        product_by_right_constant = multiply_by_constant(converted_right_constant, converted_left_variable);
        if ( product_by_right_constant )
          return product_by_right_constant;
      }
      left_node = decayed_left;
      right_node = decayed_right;
    }
    if ( !mul_bytes_rules || !mul_words_rules || *(unsigned char *)(left_node + 10) == 8 && *(unsigned char *)(right_node + 10) == 8 )
      goto build_multiplication_expression;
    if ( !ccm_header_is_integer(common_type) )
      goto build_multiplication_expression;
    half_width = ccm_type_widths[common_type[0] & 0xF];
    if ( half_width != 2 && half_width != 4 )
      goto build_multiplication_expression;
    half_width >>= 1;
    left_kind = integer_kind_code(left_node);
    left_width = ccm_type_widths[left_kind & 0xF];
    right_kind = integer_kind_code(right_node);
    right_width = ccm_type_widths[right_kind & 0xF];
    if ( (((unsigned char)left_kind ^ (unsigned char)right_kind) & 0x20) != 0
      && (*(unsigned char *)(right_node + 10) != 8 || (*(unsigned short *)(right_node + 8) & 8) != 0)
      && (*(unsigned char *)(left_node + 10) != 8 || (*(unsigned short *)(left_node + 8) & 8) != 0) )
    {
      goto build_multiplication_expression;
    }
    unsigned_bit = *(unsigned char *)(left_node + 10) != 8 || (*(unsigned short *)(left_node + 8) & 8) != 0 ? left_kind & 0x20 : right_kind & 0x20;
    if ( half_width < left_width
      && (*(unsigned char *)(left_node + 10) != 8
       || (*(unsigned short *)(left_node + 8) & 8) != 0
       || !fits_kind(*(unsigned int *)(left_node + 28), 8 * half_width, unsigned_bit == 0)) )
    {
      goto build_multiplication_expression;
    }
    if ( right_width > half_width
      && (*(unsigned char *)(right_node + 10) != 8
       || (*(unsigned short *)(right_node + 8) & 8) != 0
       || !fits_kind(*(unsigned int *)(right_node + 28), 8 * half_width, unsigned_bit == 0)) )
    {
      goto build_multiplication_expression;
    }
    for ( kind_index = 0; integer_kind_list[kind_index] && ccm_type_widths[integer_kind_list[kind_index]] != half_width; ++kind_index )
      ;
    if ( integer_kind_list[kind_index] )
    {
      half_type[0] = unsigned_bit | integer_kind_list[kind_index];
      half_type[1] = 0;
      narrow_right = backend_convert_expression_type(decayed_right, half_type);
      narrow_left = backend_convert_expression_type(decayed_left, half_type);
      return make_node(77 - (half_width == 1), narrow_left, narrow_right, (int)common_type);
    }
    else
    {
build_multiplication_expression:
      converted_right = backend_convert_expression_type(decayed_right, common_type);
      converted_left = backend_convert_expression_type(decayed_left, common_type);
      return make_binary_converted(EXPR_MULTIPLY, converted_left, converted_right);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_mul);
    return make_int_constant(0);
  }
}
