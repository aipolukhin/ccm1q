/* Inverse of test_condition (00421e02), from its code: a scalar node (header_is_scalar) is
   crunched for its condition (crunch of it, no rule, flags 1, the jump pair, no context
   opcode or slot), the value its +0x1c after; another the message "cannot test non-scalar
   type" (a trap stub: -1).  So the trace (the scalar test's record, crunch's pre-order
   record and its node state) and the node give the value (inv_test_condition_member: 1, or 0; -1 for the trap
   stub's case). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_test_condition_member(const InvNode *node, unsigned int jump_pair, int value, const InvDriverCall *calls, int count)
{
  if ( count < 1 || calls[0].kind != INV_DRIVER_IS_SCALAR || calls[0].a != (unsigned int)node )
    return 0;
  if ( !calls[0].value )
    return -1;
  return count == 3 && calls[1].kind == INV_DRIVER_CRUNCH && calls[1].a == (unsigned int)node && !calls[1].b && calls[1].c == 1
         && calls[1].d == jump_pair && !calls[1].e && !calls[1].out && calls[2].kind == INV_DRIVER_CRUNCH_STATE && value == (int)node->left_1c;
}
