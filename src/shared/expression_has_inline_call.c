#include "compiler_abi.h"
#include "compiler_operators.h"

int tree_has_opcode(SdsExpression *node, char);
int ccm1q_node_contains32(ccm1q_expression_view *node)
{
  return tree_has_opcode((SdsExpression *)node, EXPR_INLINE_CALL_RESULT);
}
