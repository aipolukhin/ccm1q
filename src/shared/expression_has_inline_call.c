#include "compiler_abi.h"
#include "compiler_operators.h"

int tree_has_opcode(SdsExpression *node, char);
int expression_has_inline_call(SdsExpression *node)
{
  return tree_has_opcode(node, EXPR_INLINE_CALL_RESULT);
}
