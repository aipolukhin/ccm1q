/* Follows the right operand of a comma or the left operand of a flagged unary node to the first indirection, then returns its operand. */
#include "compiler_abi.h"
#include "compiler_operators.h"
SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *expression);

SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *expression)
{
  const int opcode = (signed char)expression->opcode;
  if ( opcode == EXPR_COMMA )
    return cxx_find_indirection_operand((const SdsExpression *)expression->high_word_or_right);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_ASSIGNMENT) != 0 || opcode == EXPR_NEGATE_IN_PLACE || opcode == EXPR_COMPLEMENT_IN_PLACE || opcode == EXPR_EXTEND_IN_PLACE )
    return cxx_find_indirection_operand((const SdsExpression *)expression->value_or_left);
  if ( opcode == EXPR_INDIRECTION )
    return (SdsExpression *)expression->value_or_left;
  return 0;
}
