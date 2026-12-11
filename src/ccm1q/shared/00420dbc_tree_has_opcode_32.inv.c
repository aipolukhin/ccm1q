/* Inverse of tree_has_opcode_32 (00420dbc, FLIRT label _iswcntrl), from its code:
   tree_has_opcode(node, 32).  So through tree_has_opcode's inverse: the trees giving 1 hold
   a node of opcode 32, those giving 0 none (inv_tree_has_opcode_32_holds: 1 when the tree
   gives the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_tree_has_opcode_32_holds(InvNode *tree, int value)
{
  InvValueSet opcodes;
  return inv_tree_has_opcode(tree, value != 0, &opcodes) && inv_ccm_is_address_register_id_value_set_has(&opcodes, 32);
}
