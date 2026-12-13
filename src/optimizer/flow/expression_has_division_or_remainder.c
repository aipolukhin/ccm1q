#include "compiler_abi.h"
#include "compiler_operators.h"
extern int tree_has_either_opcode(SdsExpression *node, char first_opcode, char second_opcode);
int expression_has_division_or_remainder(SdsExpression *tree)
{
  return tree_has_either_opcode(tree, EXPR_DIVIDE, EXPR_REMAINDER);
}
