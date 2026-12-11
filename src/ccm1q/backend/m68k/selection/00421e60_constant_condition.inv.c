/* Inverse of constant_condition (00421e60), from its code: 0 for a node that is not a CONST
   without flag 8; else the byte constant_is_nonzero and 1.  So 1 with the byte gives the
   CONST nodes of that nonzero value (inv_constant_is_nonzero); 0 the other nodes. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_constant_condition(InvNode *node, int value, int nonzero)
{
  int constant = node->opcode_0a == 8 && !(node->flags_08 & 8);
  if ( !value )
    return !constant;
  return constant && inv_constant_is_nonzero(node, nonzero);
}
