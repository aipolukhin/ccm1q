/* Inverse of cost_order_lower (0040450b), from its code: the binding's successors in the
   cost order (+0 next, +0x14 backlink) above it (surplus +0x50 greater, or equal and the
   unsigned tie +0x28 greater) walked; none: the value the binding, nothing moved; else the
   binding unlinked (cost_order_unlink) and put after the last of them
   (ccm1q_cost_prepend), the value its backlink before.  So the value gives the order
   before: the binding (unmoved: its next not above it), or the binding right after the
   value (0: first, the cost head DAT_004b7094) with the run from the value's next now to
   the binding's backlink now all above it, the binding's next now not.  1, or 0 when the
   order is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *cost_head_lower __asm__("DAT_004b7094");

static int above(const unsigned int *other, const unsigned int *binding)
{
  return (int)other[20] > (int)binding[20] || ((int)other[20] == (int)binding[20] && other[10] > binding[10]);
}

int inv_cost_order_lower(const unsigned int *binding, const unsigned int *value)
{
  const unsigned int *at, *next = (const unsigned int *)binding[0];
  if ( next && above(next, binding) )
    return 0;
  if ( value == binding )
    return 1;
  at = value ? (const unsigned int *)value[0] : cost_head_lower;
  if ( at == binding )
    return 0;
  for ( ; at && at != binding; at = (const unsigned int *)at[0] )
    if ( !above(at, binding) )
      return 0;
  return at == binding;
}
