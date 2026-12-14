#include "compiler_abi.h"
#include "m68k_selection.h"

extern unsigned int register_masks[24];
extern int conflict_register_mask;
void ccm_spill_if_conflicting(SdsExpression *node, int mode)
{
  unsigned int mask = register_masks[node->register_id];
  if (mask & conflict_register_mask)
    backend_materialize_expression(node, mode);
}
