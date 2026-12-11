/* Inverse of apply_pending_indirection (004405c0), from its code: a pending flag byte zero
   leaves the node as the value; set, it is cleared and the value is make_indirection of
   the node.  So the flag is zero now either way; the trace tells which: no call (the flag
   before 0, the value the node) or the one make_indirection of the node (the flag before
   any of 1..255, the value its) (inv_apply_pending_indirection_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_apply_pending_indirection_member(const void *node, const unsigned char *pending, const void *value, const InvDriverCall *calls, int count)
{
  if ( *pending )
    return 0;
  if ( !count )
    return value == node;
  return count == 1 && calls[0].kind == INV_DRIVER_MAKE_INDIRECTION && calls[0].a == (unsigned int)node && calls[0].value == (unsigned int)value;
}
