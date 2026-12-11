/* Inverse of ccm1q_prepare_node_record (004147b4), from its code: the record is the current
   block at entry; ccm1q_prepare_record(the pair, no label) closes it; a node with side
   effects (has_side_effects) or a node of opcode 32 (tree_has_opcode_32) leaves it so, the
   value that predicate's; another makes its +0x24 7 and +0x30 a copy of the node
   (copy_expression_tree), the value the copy.  So the trace (prepare_record's pre-order
   record with the block at entry) gives the record; the node is a preimage when the
   predicates and the copy say so (the copy's inverse and inv_ccm1q_set_node_record_copied_from), the record's
   +0x24 and +0x30 before any (inv_ccm1q_prepare_node_record_member: 1, or 0; -1 when
   has_side_effects's inverse reaches its table failure). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_ccm1q_prepare_node_record_member(const unsigned int *pair, InvNode *node, unsigned int value, const InvDriverCall *calls, int count)
{
  const unsigned char *record;
  InvNode *copy;
  int effects, nodes;
  if ( count < 1 || calls[0].kind != INV_DRIVER_PREPARE_RECORD || calls[0].a != (unsigned int)pair || calls[0].b )
    return 0;
  record = (const unsigned char *)calls[0].c;
  if ( count < 2 || calls[1].kind != INV_DRIVER_HAS_SIDE_EFFECTS || calls[1].a != (unsigned int)node )   /* (the effects test's record, batch 143) */
    return 0;
  effects = calls[1].value != 0;
  if ( effects )
    return count == 2 && value == calls[1].value && record[36] == 2;
  if ( inv_tree_has_opcode_32_holds(node, 1) )
    return count == 2 && value != 0 && record[36] == 2;
  copy = *(InvNode *const *)(record + 48);   /* (the copy's record, batch 129) */
  return count == 3 && calls[2].kind == INV_DRIVER_COPY_TREE && calls[2].a == (unsigned int)node && calls[2].value == (unsigned int)copy && record[36] == 7
         && value == (unsigned int)copy && inv_copy_expression_tree(copy, &nodes) && inv_ccm1q_set_node_record_copied_from(copy, node);
}
