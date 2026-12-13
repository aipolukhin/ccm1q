/* Select multiplication after converting both operands to a common type. */
#include "compiler_abi.h"
#include "expression_operands.h"

unsigned char *decay_operand(unsigned char *);
int arithmetic_conversion_code(SdsTypeHeader *, SdsTypeHeader *);
SdsExpression *backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
int multiply_by_constant(int constant, int operand);
int ccm_header_is_integer(SdsTypeHeader *);
extern SdsInstructionRule *mul_bytes_rules[];
extern SdsInstructionRule *mul_words_rules[];
extern short ccm_type_widths[];
int integer_kind_code(SdsTypeHeader *);
int fits_kind(int value, int width, int signed_kind);
extern int integer_kind_list[5];
int make_node(char opcode, int left, int right, int type_header);
SdsExpression *make_binary_converted(int opcode, SdsExpression *left, SdsExpression *right);
int report_error_with_text(char *format, int);
extern char str_invalid_type_for[];
extern char str_op_mul[];
int make_int_constant(int value);

SdsExpression *make_multiplication_expression(SdsExpression *left, SdsExpression *right)
{
  left = (SdsExpression *)decay_operand((unsigned char *)left);
  right = (SdsExpression *)decay_operand((unsigned char *)right);
  SdsTypeHeader common = { .kind_qualifiers = arithmetic_conversion_code(&left->type_header,
                                                                       &right->type_header) };
  if ( !common.kind_qualifiers )
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_mul);
    return (SdsExpression *)make_int_constant(0);
  }

  int integer_product = ccm_header_is_integer(&common);
  int left_literal = expression_is_literal(left);
  int right_literal = expression_is_literal(right);
  if ( integer_product && left_literal != right_literal )
  {
    SdsExpression *variable = backend_convert_expression_type(left_literal ? right : left, &common);
    SdsExpression *literal = backend_convert_expression_type(left_literal ? left : right, &common);
    SdsExpression *product = (SdsExpression *)multiply_by_constant((int)literal, (int)variable);
    if ( product )
      return product;
    left_literal = expression_is_literal(left);
    right_literal = expression_is_literal(right);
  }

  if ( !mul_bytes_rules[0] || !mul_words_rules[0] || !integer_product
    || (left->opcode == EXPR_CONSTANT && right->opcode == EXPR_CONSTANT) )
    goto build_multiplication;

  int width = ccm_type_widths[common.kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
  if ( width != 2 && width != 4 )
    goto build_multiplication;

  int half_width = width / 2;
  int left_kind = integer_kind_code(&left->type_header);
  int right_kind = integer_kind_code(&right->type_header);
  int left_width = ccm_type_widths[left_kind & CCM1Q_TYPE_BASE_MASK];
  int right_width = ccm_type_widths[right_kind & CCM1Q_TYPE_BASE_MASK];
  if ( ((left_kind ^ right_kind) & CCM1Q_TYPE_UNSIGNED) && !left_literal && !right_literal )
    goto build_multiplication;

  int unsigned_kind = (left_literal ? right_kind : left_kind) & CCM1Q_TYPE_UNSIGNED;
  if ( left_width > half_width
    && (!left_literal || !fits_kind(left->value_or_left, 8 * half_width, !unsigned_kind)) )
    goto build_multiplication;
  if ( right_width > half_width
    && (!right_literal || !fits_kind(right->value_or_left, 8 * half_width, !unsigned_kind)) )
    goto build_multiplication;

  const int *kind = integer_kind_list;
  while ( *kind && ccm_type_widths[*kind] != half_width )
    ++kind;
  if ( *kind )
  {
    SdsTypeHeader narrowed = { .kind_qualifiers = unsigned_kind | *kind };
    right = backend_convert_expression_type(right, &narrowed);
    left = backend_convert_expression_type(left, &narrowed);
    int opcode = half_width == 1 ? EXPR_MULTIPLY_BYTES : EXPR_MULTIPLY_WORDS;
    return (SdsExpression *)make_node(opcode, (int)left, (int)right, (int)&common);
  }

build_multiplication:
  right = backend_convert_expression_type(right, &common);
  left = backend_convert_expression_type(left, &common);
  return make_binary_converted(EXPR_MULTIPLY, left, right);
}
