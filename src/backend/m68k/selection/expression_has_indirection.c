#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

int expression_has_indirection(SdsExpression *tree)
{
  return tree_has_opcode(tree, EXPR_INDIRECTION);
}
