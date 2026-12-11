/* Inverse of make_address_node (0048ae42), from its code: make_unary_node of opcode 20, the source header itself as its left, the
   pointer to it as its type.  So the source header is the left (its type by
   inv_make_pointer_type). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_address_node(const InvNode *node, unsigned int *header, InvPointerTypeSource *source)
{
  int opcode;
  unsigned int left;
  InvType type;
  if ( !inv_make_unary_node(node, &opcode, &left, &type) || opcode != 20 )
    return 0;
  *header = left;
  return inv_make_pointer_type(&node->type, source);
}
