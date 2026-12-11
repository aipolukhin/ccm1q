/* Inverse of is_flagged_variable_indirection (004557da), from its code: an indirection
   (19) of a VARIABLE (9) whose symbol has the bit 0x40 at +0x0a.  So the value gives those
   nodes (1) or the rest (0); inv_is_flagged_variable_indirection_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_is_flagged_variable_indirection_holds(const InvNode *node, int value)
{
  int in = node && node->opcode_0a == 19 && ((const InvNode *)node->left_1c)->opcode_0a == 9
           && (((const unsigned char *)((const InvNode *)node->left_1c)->left_1c)[10] & 0x40);
  return in == (value != 0);
}
