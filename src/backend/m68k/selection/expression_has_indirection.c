#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int tree_has_opcode(int, char);
int expression_has_indirection(int tree)
{
  return tree_has_opcode(tree, EXPR_INDIRECTION);
}
