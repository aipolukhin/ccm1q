#include "compiler_abi.h"
extern int __cdecl tree_has_either_opcode(SdsExpression *node, char first_opcode, char second_opcode);
int __cdecl contains_conditional(SdsExpression *tree);

int __cdecl contains_conditional(SdsExpression *tree)
{
  return tree_has_either_opcode(tree, 96, 97);
}
