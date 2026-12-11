/* Inverse of make_unary_node (0040b670), from its code: a node allocated with the opcode, the left and the type copied.  So the
   node gives them back (its right and third as the allocator left them: any). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_unary_node(const InvNode *node, int *opcode, unsigned int *left, InvType *type)
{
  if ( node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18 )
    return 0;
  *opcode = node->opcode_0a, *left = node->left_1c, *type = node->type;
  return 1;
}
