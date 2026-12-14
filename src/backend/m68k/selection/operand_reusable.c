#include "compiler_abi.h"
#include "m68k_selection.h"
#include "expression_operands.h"
#include "compiler_operators.h"


bool operand_reusable(const SdsExpression *expression)
{
  const SdsExpression *left = expression->left_operand;
  SdsExpression *right = expression->right_operand;

  if (left->opcode == EXPR_REGISTER &&
      (left->register_id == (unsigned int)-1 || !find_register_node(right, left->register_id)))
    return 1;
  return left->opcode == EXPR_INDIRECTION && !expression_has_indirection(right);
}
