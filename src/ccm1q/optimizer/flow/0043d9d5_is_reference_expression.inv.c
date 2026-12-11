/* Inverse of is_reference_expression (0043d9d5), from its code: an indirection (19) or a
   REG (10), or under the C++ dialect (opt_50) one of two dialect predicates.  So the value
   gives the nodes of those opcodes (1) or the rest (0); -1 under the dialect (its
   predicates are not in the C build). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_50_reference __asm__("DAT_004be690");

int inv_is_reference_expression_holds(const InvNode *node, int value)
{
  if ( opt_50_reference )
    return -1;
  return (node->opcode_0a == 19 || node->opcode_0a == 10) == (value != 0);
}
