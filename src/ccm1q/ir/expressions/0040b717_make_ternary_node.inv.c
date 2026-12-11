/* Inverse of make_ternary_node (0040b717), from its code: a node allocated with the
   opcode, left, right, third and the type copied.  So the node gives them back. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_ternary_node(const InvNode *node, int *opcode, unsigned int *left, unsigned int *right, unsigned int *third, InvType *type)
{
  if ( node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18 )
    return 0;
  *opcode = (signed char)node->opcode_0a, *left = node->left_1c, *right = node->right_20, *third = node->third_24, *type = node->type;
  return 1;
}
