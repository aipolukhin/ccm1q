/* Inverse of pushes_flagged_40 (0045a60e), from its code: a COMMA_VALUE node (50) the or of
   its right (+0x20) and left (+0x1c) operands' values, any other node 1 when a PUSH (33)
   with flag 0x40 at +8, else 0.  The state is not changed, so the value is read by the
   same rule over the comma tree (an explicit stack): 1 when it is the call's, 0 not, -1
   past the stack. */
#include "ccm1q_raw.h"
#include "inverse.h"
#define STACK 65536
static const InvNode *stack[STACK];
int inv_pushes_flagged_40_holds(const InvNode *node, int value)
{
  int depth = 0, any = 0;
  stack[depth++] = node;
  while ( depth )
  {
    node = stack[--depth];
    if ( node->opcode_0a == 50 )
    {
      if ( depth + 2 > STACK )
        return -1;
      stack[depth++] = (const InvNode *)node->right_20, stack[depth++] = (const InvNode *)node->left_1c;
    }
    else
      any |= node->opcode_0a == 33 && (node->flags_08 & 0x40);
  }
  return value == any;
}
