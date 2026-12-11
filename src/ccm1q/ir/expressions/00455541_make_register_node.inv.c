/* Inverse of make_register_node (00455541), from its code: a node allocated, REG (opcode 10), the register in +0x1c, the type copied.
   So a REG node gives them back. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_register_node(const InvNode *node, int *register_id, InvType *type)
{
  if ( node->opcode_0a != 10 || node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18 )
    return 0;
  *register_id = (int)node->left_1c, *type = node->type;
  return 1;
}
