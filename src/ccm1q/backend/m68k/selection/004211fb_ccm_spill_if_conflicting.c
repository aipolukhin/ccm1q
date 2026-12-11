/* 004211fb ccm_spill_if_conflicting (READ: crunch spec) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int __cdecl backend_materialize_expression(int a1, int a2) __asm__("FUN_0042101d");
extern int conflict_register_mask __asm__("DAT_004bdc70");
int __cdecl ccm_spill_if_conflicting(int node, int mode) __asm__("FUN_004211fb");

int __cdecl ccm_spill_if_conflicting(int node, int mode)
{
  int node_register_mask; // eax

  node_register_mask = register_masks[*(_DWORD *)(node + 28)];
  if ( (node_register_mask & conflict_register_mask) != 0 )
    return backend_materialize_expression(node, mode);
  return node_register_mask;
}
