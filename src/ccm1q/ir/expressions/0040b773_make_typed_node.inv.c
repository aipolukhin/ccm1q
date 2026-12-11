/* Inverse of make_typed_node (0040b773), from its code: a new node (node_allocate: +8, +0x0c,
   +0x10, +0x14, +0x18 cleared) with the opcode's byte at +0x0a, the left, right and third
   words at +0x1c, +0x20, +0x24, the type header's two words copied (copy_words8); the
   value it.  So the arguments are the node's (the opcode any with that byte, the type any
   header with those words) (inv_make_typed_node: 1 and them in out[4] (opcode byte, left,
   right, third) when the node is so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_typed_node(const InvNode *node, const unsigned int *type, unsigned int *out)
{
  if ( !node || node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18
       || ((const unsigned int *)node)[0] != type[0] || ((const unsigned int *)node)[1] != type[1] )
    return 0;
  out[0] = node->opcode_0a, out[1] = node->left_1c, out[2] = node->right_20, out[3] = node->third_24;
  return 1;
}
