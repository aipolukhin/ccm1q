/* Inverse of ccm_release_tree_registers (00420fc8), from its code: ccm_release_node_register
   for each temporary REG node of the tree (ccm_walk_temporary_register_nodes: register not
   -1 and its mask missing registers_taken).  So the busy mask before had the busy bits and
   any of those registers' masks: their union (the walk, with a callback collecting them). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void __cdecl walk_temporaries_release(InvNode *tree, void (__cdecl *callback)(InvNode *, int), int flag) __asm__("FUN_00420edd");
extern unsigned int register_masks_release_tree[24] __asm__("DAT_004bc490");
static unsigned int freed_bits;

static void __cdecl collect_released(InvNode *node, int flag)
{
  (void)flag;
  freed_bits |= register_masks_release_tree[node->left_1c];
}

unsigned int inv_ccm_release_tree_registers(InvNode *tree)
{
  freed_bits = 0;
  walk_temporaries_release(tree, collect_released, 0);
  return freed_bits;
}
