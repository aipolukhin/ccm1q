/* Inverse of make_symbol_node (004554f0), from its code: a node allocated, SYMBOL (12), the entry in +0x1c, +0x20 0, the type the
   pointer to the source type (make_pointer_type).  So the entry, and the source type by
   inv_make_pointer_type. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_symbol_node(const InvNode *node, unsigned int *entry, InvPointerTypeSource *source)
{
  if ( node->opcode_0a != 12 || node->right_20 )
    return 0;
  *entry = node->left_1c;
  return inv_make_pointer_type(&node->type, source);
}
