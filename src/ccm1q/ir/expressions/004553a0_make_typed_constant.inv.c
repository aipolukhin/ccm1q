/* Inverse of make_typed_constant (004553a0), from its code: a CONST node (8) with the value
   and the type copied, then normalize_constant.  So the type is the node's, the value by
   inv_normalize_constant. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_typed_constant(InvNode *node, InvType *type, InvNormalizedConstant *value)
{
  if ( node->opcode_0a != 8 || node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18 )
    return 0;
  *type = node->type;
  return inv_normalize_constant(node, value);
}
