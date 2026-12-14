#include "compiler_abi.h"
#include "expression_operands.h"

extern int register_mask_used;
extern int wanted_register_mask;
extern unsigned int register_masks[24];
void register_operand_in_mask_callback(SdsExpression *);
int tree_uses_register_mask(int tree, int mask_register)
{
  register_mask_used = 0;
  wanted_register_mask = register_masks[mask_register];
  ccm_walk_tree_preorder((SdsExpression *)tree, register_operand_in_mask_callback);
  return register_mask_used;
}
