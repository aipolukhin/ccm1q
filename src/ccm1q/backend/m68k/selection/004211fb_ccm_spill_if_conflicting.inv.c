/* Inverse of ccm_spill_if_conflicting (004211fb), from its code: the node's register's mask
   (register_masks of +0x1c) meeting conflict_register_mask materializes the node
   (backend_materialize_expression with the mode), the value its; else the value the mask.
   So the trace (the materialization's pre-order record with the node's register at its
   entry) or the mask gives the case (inv_ccm_spill_if_conflicting_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_conflict[24] __asm__("DAT_004bc490");
extern unsigned int conflict_register_mask_spill __asm__("DAT_004bdc70");
int inv_ccm_spill_if_conflicting_member(const unsigned char *node, int mode, int value, const InvDriverCall *calls, int count)
{
  unsigned int node_register;
  if ( !count )
  {
    node_register = *(const unsigned int *)(node + 28);
    return node_register < 24 && !(register_masks_conflict[node_register] & conflict_register_mask_spill) && value == (int)register_masks_conflict[node_register];
  }
  node_register = calls[0].c;
  return count == 1 && calls[0].kind == INV_DRIVER_MATERIALIZE && calls[0].a == (unsigned int)node && (int)calls[0].b == mode && node_register < 24
         && (register_masks_conflict[node_register] & conflict_register_mask_spill);
}
