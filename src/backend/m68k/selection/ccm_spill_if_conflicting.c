#include "compiler_abi.h"
extern unsigned int register_masks[24];
extern int __cdecl backend_materialize_expression(int, int);
extern int conflict_register_mask;
int __cdecl ccm_spill_if_conflicting(int node, int mode);

int __cdecl ccm_spill_if_conflicting(int node, int mode)
{
  int node_register_mask;

  node_register_mask = register_masks[*(unsigned int *)(node + 28)];
  if ( (node_register_mask & conflict_register_mask) != 0 )
    return backend_materialize_expression(node, mode);
  return node_register_mask;
}
