/* Inverse of copy_expression_tree (00421931), from its code: each node copied
   (backend_copy_expression_node: +0x18 cleared), its flag 0x80 cleared, the +0x10 chain and
   the children (leaf 0x10, unary 0x20, 0x40 no third) copied the same way.  So the source
   tree has the copy's shape and fields, flag 0x80 and +0x18 any at every node: 1 when the
   copy is one (those cleared everywhere), its nodes counted in *nodes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_copy_tree[98] __asm__("DAT_004bd5a0");

static int copied(const InvNode *node, int *nodes, int depth)
{
  int f;
  if ( !node )
    return 1;
  if ( depth > 512 || (node->flags_08 & 0x80) || node->unknown_18 )
    return 0;
  ++*nodes;
  if ( !copied((const InvNode *)node->unknown_10, nodes, depth + 1) )
    return 0;
  f = backend_opcode_class_flags_copy_tree[(signed char)node->opcode_0a];
  if ( f & 0x10 )
    return 1;
  if ( !copied((const InvNode *)node->left_1c, nodes, depth + 1) )
    return 0;
  if ( f & 0x20 )
    return 1;
  if ( !copied((const InvNode *)node->right_20, nodes, depth + 1) )
    return 0;
  return f & 0x40 ? 1 : copied((const InvNode *)node->third_24, nodes, depth + 1);
}

int inv_copy_expression_tree(const InvNode *copy, int *nodes)
{
  *nodes = 0;
  return copied(copy, nodes, 0);
}
