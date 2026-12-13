#include "compiler_abi.h"
extern char wanted_opcode;
extern int opcode_present;
extern void ccm_walk_tree_preorder(SdsExpression *node, void (*callback)(SdsExpression *));
extern void opcode_present_callback(SdsExpression *);
int tree_has_either_opcode(SdsExpression *node, char first_opcode, char second_opcode)
{
  wanted_opcode = first_opcode;
  opcode_present = 0;
  ccm_walk_tree_preorder(node, opcode_present_callback);
  if ( !opcode_present )
  {
    wanted_opcode = second_opcode;
    ccm_walk_tree_preorder(node, opcode_present_callback);
  }
  return opcode_present;
}
