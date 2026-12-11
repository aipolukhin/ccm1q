/* Inverse of ccm1q_set_node_record (00408cb8), from its code: a node with side effects
   (has_side_effects) or a node of opcode 32 (tree_has_opcode_32) has the record made an
   existing one (ccm1q_record_existing: +0x24 2, flag 8, +0x2c 0); another makes +0x24 7,
   flag 8 (+4), +0x2c 0 and +0x30 a copy of the node (copy_expression_tree); the value the
   record.  So the record after tells the case: an existing one for the nodes with an effect,
   the copy's for the nodes the copy was made of (its shape and fields; flag 0x80 and +0x18
   any at every node: copy_expression_tree's inverse) without one
   (inv_ccm1q_set_node_record_holds: 1 when the node is a preimage, 0 not; -1 when
   has_side_effects's inverse reaches its table failure).  The record's other words before
   are kept, +0x24, +0x2c, +0x30 before any. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_node_record[98] __asm__("DAT_004bd5a0");

/* the node is one the copy was made of: the same 48 bytes but flag 0x80, +0x18 and the
   children, the children the same way (leaf 0x10, unary 0x20, 0x40 no third) */
static int copied_from_depth(const InvNode *copy, const InvNode *node, int depth)
{
  InvNode a, b;
  int f;
  if ( !copy || !node )
    return copy == node;
  if ( depth > 512 )
    return 0;
  f = backend_opcode_class_flags_node_record[(signed char)copy->opcode_0a];
  a = *copy, b = *node;
  a.flags_08 &= ~0x80, b.flags_08 &= ~0x80, a.unknown_18 = b.unknown_18 = 0, a.unknown_10 = b.unknown_10 = 0;
  if ( !(f & 0x10) )
  {
    a.left_1c = b.left_1c = 0;
    if ( !(f & 0x20) )
    {
      a.right_20 = b.right_20 = 0;
      if ( !(f & 0x40) )
        a.third_24 = b.third_24 = 0;
    }
  }
  if ( memcmp(&a, &b, sizeof(a)) || !copied_from_depth((const InvNode *)copy->unknown_10, (const InvNode *)node->unknown_10, depth + 1) )
    return 0;
  if ( f & 0x10 )
    return 1;
  if ( !copied_from_depth((const InvNode *)copy->left_1c, (const InvNode *)node->left_1c, depth + 1) )
    return 0;
  if ( f & 0x20 )
    return 1;
  if ( !copied_from_depth((const InvNode *)copy->right_20, (const InvNode *)node->right_20, depth + 1) )
    return 0;
  return f & 0x40 ? 1 : copied_from_depth((const InvNode *)copy->third_24, (const InvNode *)node->third_24, depth + 1);
}

/* the node is one the copy was made of (shared with ccm1q_prepare_node_record's inverse) */
int inv_ccm1q_set_node_record_copied_from(const InvNode *copy, const InvNode *node)
{
  return copied_from_depth(copy, node, 0);
}

int inv_ccm1q_set_node_record_holds(const unsigned char *record, InvNode *node, const void *value)
{
  int effects, nodes;
  if ( value != record || (effects = inv_has_side_effects_holds(node, 1)) < 0 )
    return value != record ? 0 : -1;
  if ( record[36] == 2 )
    return inv_ccm1q_record_existing(record) && (effects || inv_tree_has_opcode_32_holds(node, 1));
  return record[36] == 7 && (record[4] & 8) && !*(const unsigned int *)(record + 44) && !effects && inv_tree_has_opcode_32_holds(node, 0)
         && inv_copy_expression_tree(*(InvNode *const *)(record + 48), &nodes) && inv_ccm1q_set_node_record_copied_from(*(InvNode *const *)(record + 48), node);
}
