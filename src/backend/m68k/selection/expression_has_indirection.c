#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl tree_has_opcode(int, char);
int __cdecl expression_has_indirection(int tree);

int __cdecl expression_has_indirection(int tree)
{
  return tree_has_opcode(tree, EXPR_INDIRECTION);
}
