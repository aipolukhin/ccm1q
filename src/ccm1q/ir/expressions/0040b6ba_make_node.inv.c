/* Inverse of make_node (0040b6ba), from its code: a node allocated (node_allocate: five fields cleared) with the opcode, left, right,
   third 0 and the type copied (copy_words8).  So the node gives them back; 0 when its
   third or allocation fields are not those. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_node(const InvNode *node, int *opcode, unsigned int *left, unsigned int *right, InvType *type)
{
  if ( node->third_24 || node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18 )
    return 0;
  *opcode = (signed char)node->opcode_0a, *left = node->left_1c, *right = node->right_20, *type = node->type;
  return 1;
}
