/* Inverse of make_register_pointer_node (00455588), from its code: a new node
   (node_allocate: flags and +0x0c..+0x18 cleared) of opcode REG (10) with the entry at
   +0x1c, its type a pointer to the type given (make_pointer_type), the value it.  So the
   value is such a REG node of the entry (make_register_node's inverse) and the type given
   one of make_pointer_type's sources of its type (inv_make_register_pointer_node_holds:
   1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_register_pointer_node_holds(const InvNode *node, unsigned int entry, const InvType *type_before)
{
  int got;
  InvType type;
  InvPointerTypeSource source;
  return inv_make_register_node(node, &got, &type) && (unsigned int)got == entry && inv_make_pointer_type(&node->type, &source)
         && inv_make_pointer_type_source_holds(&source, type_before);
}
