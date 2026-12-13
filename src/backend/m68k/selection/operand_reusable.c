#include "compiler_abi.h"
#include "compiler_operators.h"

int find_register_node(int tree, int register_id);
int expression_has_indirection(int tree);

int operand_reusable(int expression_address)
{
  const SdsExpression *expression = (const SdsExpression *)expression_address;
  const SdsExpression *left = (const SdsExpression *)expression->value_or_left;
  int right = expression->high_word_or_right;

  if (left->opcode == EXPR_REGISTER &&
      (left->value_or_left == (unsigned int)-1 || !find_register_node(right, left->value_or_left)))
    return 1;
  return left->opcode == EXPR_INDIRECTION && !expression_has_indirection(right);
}
