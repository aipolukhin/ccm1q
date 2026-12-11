/* Inverse of operand_reusable (00420e1a), from its code: for the node's left operand a REG
   of register -1 or of one the right tree has no REG node of (find_register_node), or an
   opcode-19 left with no opcode 19 in the right tree.  So for the right tree the left
   operands giving 1 are: REG of -1 and of the registers but the right tree's REG values
   (*registers), and opcode 19 when the right tree has none (*indirect_ok); 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_operand_reusable(InvNode *right, InvValueSet *registers, int *indirect_ok)
{
  InvValueSet opcodes;
  int ok = inv_find_register_node(right, 0, registers);   /* (result 0: every register but the tree's) */
  if ( registers->except )
  {
    /* -1 always reusable: take it out of the excepted values */
    int k, q = 0;
    for ( k = 0; k < registers->count; ++k )
      if ( registers->value[k] != -1 )
        registers->value[q++] = registers->value[k];
    registers->count = q;
  }
  inv_tree_has_opcode(right, 1, &opcodes);
  *indirect_ok = !inv_ccm_is_address_register_id_value_set_has(&opcodes, 19);
  return ok;
}
