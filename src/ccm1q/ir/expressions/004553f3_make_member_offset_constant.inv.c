/* Inverse of make_member_offset_constant (004553f3), from its code: make_typed_constant of
   the offset with the pointer to the source type.  So the offset by inv_make_typed_constant,
   the source type by inv_make_pointer_type of the node's type. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_member_offset_constant(InvNode *node, InvPointerTypeSource *source, InvNormalizedConstant *offset)
{
  InvType type;
  return inv_make_typed_constant(node, &type, offset) && inv_make_pointer_type(&type, source);
}
