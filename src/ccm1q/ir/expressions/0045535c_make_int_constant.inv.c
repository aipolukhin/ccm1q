/* Inverse of make_int_constant (0045535c), from its code: a node allocated, CONST (8) of kind 4 without derivations, the value in
   +0x1c (the other type words as the allocator left them).  So such a node gives the
   value back. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_int_constant(const InvNode *node, int *value)
{
  if ( node->opcode_0a != 8 || node->type.kind_qualifiers != 4 || node->type.derivation_count || node->flags_08 || node->unknown_0c || node->unknown_10 || node->unknown_14 || node->unknown_18 )
    return 0;
  *value = (int)node->left_1c;
  return 1;
}
