/* Inverse of negate_in_place (0045020f), from its code: a copy of the node
   (backend_copy_expression_node: its +0x18 0), make_logical_not of the copy, and that
   result's 48 bytes copied into the node.  So the node after holds a make_logical_not
   result (inv_make_logical_not_node: its ways); the node before: the copy before with any
   +0x18 — for a new 18 (way 4) the copy is its left (*copy, as it is), for the in-place
   ways the result's own preimage (inv_make_logical_not_node's description).  The ways
   (0: none). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_negate_in_place(const InvNode *node, unsigned int *copy)
{
  unsigned int decayed = 0;
  int ways = inv_make_logical_not_node(node, &decayed);
  *copy = ways & 4 ? decayed : 0;
  return ways;
}
