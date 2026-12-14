#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

int expression_has_inline_call(SdsExpression *node)
{
  return tree_has_opcode(node, EXPR_INLINE_CALL_RESULT);
}
