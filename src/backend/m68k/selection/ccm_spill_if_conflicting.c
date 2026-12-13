#include "compiler_abi.h"

extern unsigned int register_masks[24];
void backend_materialize_expression(SdsExpression *node, int mode);
extern int conflict_register_mask;
void ccm_spill_if_conflicting(int node_address, int mode)
{
  SdsExpression *node = (SdsExpression *)node_address;
  unsigned int mask = register_masks[node->value_or_left];
  if (mask & conflict_register_mask)
    backend_materialize_expression(node, mode);
}
