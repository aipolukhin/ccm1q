/* Inverse of is_variable_address (0043d689), from its code: a VARIABLE (9), or an ADD of a
   CONST and a VARIABLE (either order: the constant on the left first), gives 1, its entry
   (+0x1c) in *entry and the entry marked 0x800000 (+8); else *entry 0 and 0.  So the nodes
   giving a value are read by that (inv_is_variable_address_holds; *mark_any the entry's
   mark before any). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_is_variable_address_holds(const InvNode *node, int value, unsigned int entry, int *mark_any)
{
  const InvNode *variable = 0;
  *mark_any = 0;
  if ( node->opcode_0a == 9 )
    variable = node;
  else if ( node->opcode_0a == 72 && ((const InvNode *)node->left_1c)->opcode_0a == 8 && ((const InvNode *)node->right_20)->opcode_0a == 9 )
    variable = (const InvNode *)node->right_20;
  else if ( node->opcode_0a == 72 && ((const InvNode *)node->right_20)->opcode_0a == 8 && ((const InvNode *)node->left_1c)->opcode_0a == 9 )
    variable = (const InvNode *)node->left_1c;
  if ( !variable )
    return value == 0 && !entry;
  *mark_any = 1;
  return value == 1 && entry == variable->left_1c && (*(const unsigned int *)(variable->left_1c + 8) & 0x800000);
}
