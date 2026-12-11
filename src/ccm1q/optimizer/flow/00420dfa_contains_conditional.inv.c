/* Inverse of contains_conditional (00420dfa), from its code: tree_has_either_opcode with 96 and 97.
   So the value and the walker's globals are read by its inverse
   (inv_tree_has_either_opcode_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_contains_conditional_holds(const InvNode *node, int value)
{
  return inv_tree_has_either_opcode_holds(node, 96, 97, value);
}
