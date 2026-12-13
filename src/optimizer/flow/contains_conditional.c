#include "compiler_abi.h"
extern int tree_has_either_opcode(SdsExpression *node, char first_opcode, char second_opcode);
int contains_conditional(SdsExpression *tree)
{
  return tree_has_either_opcode(tree, 96, 97);
}
