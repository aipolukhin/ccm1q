/* Build integer AND, XOR or OR after operand decay. Diagnose noninteger operands and
 * return zero. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern SdsExpression *__cdecl make_binary_converted(int opcode, SdsExpression *first, SdsExpression *second);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_or;
extern char str_op_xor;
extern char str_op_and;
extern int __cdecl make_int_constant(int);
SdsExpression *__cdecl make_bitwise_expression(int opcode, SdsTypeHeader *left_operand, SdsTypeHeader *right_operand);

SdsExpression *__cdecl make_bitwise_expression(int opcode, SdsTypeHeader *left_operand, SdsTypeHeader *right_operand)
{
  SdsExpression *decayed_left;
  SdsExpression *decayed_right;

  decayed_left = (SdsExpression *)decay_operand(left_operand);
  decayed_right = (SdsExpression *)decay_operand(right_operand);
  if ( ccm_header_is_integer(&decayed_left->type_header) && ccm_header_is_integer(&decayed_right->type_header) )
    return make_binary_converted(opcode, decayed_left, decayed_right);
  if ( opcode == EXPR_BITWISE_OR )
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_or);
  }
  else if ( opcode == EXPR_BITWISE_XOR )
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_xor);
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_and);
  }
  return (SdsExpression *)make_int_constant(0);
}
