#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl tree_has_opcode(SdsExpression *node, char);
int __cdecl expression_has_inline_call(ccm1q_expression_view *node);

int __cdecl expression_has_inline_call(ccm1q_expression_view *node)
{
  return tree_has_opcode((SdsExpression *)node, EXPR_INLINE_CALL_RESULT);
}
