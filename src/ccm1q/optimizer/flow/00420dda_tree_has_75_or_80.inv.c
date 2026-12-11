/* Inverse of tree_has_75_or_80 (00420dda), from its code: tree_has_either_opcode with 75 and 80.
   So the value and the walker's globals are read by its inverse
   (inv_tree_has_either_opcode_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_tree_has_75_or_80_holds(const InvNode *node, int value)
{
  return inv_tree_has_either_opcode_holds(node, 75, 80, value);
}
