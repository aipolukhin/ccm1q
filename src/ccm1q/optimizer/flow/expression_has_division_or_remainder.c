#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl tree_has_either_opcode(SdsExpression *node, char first_opcode, char second_opcode);
int __cdecl expression_has_division_or_remainder(SdsExpression *tree);

int __cdecl expression_has_division_or_remainder(SdsExpression *tree)
{
  return tree_has_either_opcode(tree, EXPR_DIVIDE, EXPR_REMAINDER);
}
