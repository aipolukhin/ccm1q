#include "compiler_abi.h"
#include "type_queries.h"
#include "compiler_operators.h"

int is_simple_address(int expression)
{
  const SdsExpression *node = (const SdsExpression *)expression;
  int left_opcode;
  int right_opcode;
  int expression_opcode;
  int address_opcode;
  const SdsExpression *indirect_address;

  expression_opcode = (signed char)node->opcode;
  if ( (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 1;
  if ( expression_opcode != EXPR_INDIRECTION || pointer_access_is_volatile(&node->left_operand->type_header) )
    return 0;
  indirect_address = node->left_operand;
  address_opcode = (signed char)indirect_address->opcode;
  if ( (backend_opcode_class_flags[address_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 1;
  if ( address_opcode == EXPR_ADD )
  {
    const SdsExpression *left = indirect_address->left_operand;
    const SdsExpression *right = indirect_address->right_operand;
    left_opcode = (signed char)left->opcode;
    right_opcode = (signed char)right->opcode;
    if ( right_opcode == EXPR_CONSTANT && left_opcode == EXPR_VARIABLE )
      return 1;
    if ( left_opcode == EXPR_CONSTANT && right_opcode == EXPR_VARIABLE )
      return 1;
  }
  return 0;
}
