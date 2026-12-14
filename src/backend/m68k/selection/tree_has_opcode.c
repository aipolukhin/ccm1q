#include "compiler_abi.h"
#include "expression_operands.h"

extern char wanted_opcode;
extern int opcode_present;
void opcode_present_callback(SdsExpression *);
int tree_has_opcode(SdsExpression *node, char wanted_code)
{
  wanted_opcode = wanted_code;
  opcode_present = 0;
  ccm_walk_tree_preorder(node, opcode_present_callback);
  return opcode_present;
}
