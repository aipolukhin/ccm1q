/* Inverse of tree_uses_register_mask (00420a89), from its code: the flag reset, the
   register's mask wanted, the walk setting it for a node of classes 0x84 whose left REG
   operand (not -1) has a mask meeting it.  So for the tree: the union of those operands'
   masks; the registers giving 1 are those whose mask meets it (a mask of the 24 register
   ids), 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void __cdecl walk_tree_mask(InvNode *node, void (__cdecl *callback)(InvNode *)) __asm__("FUN_00420960");
extern unsigned int register_masks_tree[24] __asm__("DAT_004bc490");
extern char backend_opcode_class_flags_tree[98] __asm__("DAT_004bd5a0");
static unsigned int operand_masks;

static void __cdecl collect_operand_mask(InvNode *node)
{
  const InvNode *operand;
  if ( !(backend_opcode_class_flags_tree[(signed char)node->opcode_0a] & 0x84) )
    return;
  operand = (const InvNode *)node->left_1c;
  if ( operand->opcode_0a == 10 && (int)operand->left_1c != -1 )
    operand_masks |= register_masks_tree[operand->left_1c];
}

unsigned int inv_tree_uses_register_mask(InvNode *tree)
{
  unsigned int registers = 0;
  int k;
  operand_masks = 0;
  walk_tree_mask(tree, collect_operand_mask);
  for ( k = 0; k < 24; ++k )
    if ( register_masks_tree[k] & operand_masks )
      registers |= 1u << k;
  return registers;
}
