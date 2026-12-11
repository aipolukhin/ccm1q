/* Inverse of cost_order_raise (004042d7), from its code: the binding's flag 4 set; unless
   its flags have 0x28, its score (+0x48) weighted_cost of its scales (+0x40) and counts
   (+0x38) and its surplus (+0x4c) the score less cost_threshold(kind, 1); the surplus
   +0x50 the +0x4c one; from its backlink (a kind-18 binding whose parent has flag 4 and
   the same surplus: the parent's backlink) the walk back over those below it (surplus
   +0x50 less, or equal and the unsigned tie +0x28 greater); the binding moved after where
   it stops (cost_order_unlink, ccm1q_cost_prepend) when that is not its backlink; the
   value its next before.  So the value gives the order before: the binding right before
   the value (the last for 0); after, the binding where the walk from the start stops
   (the start read on the order before), or unmoved.  The score and surplus before any
   when recomputed (*recomputed), the flag 4 before any.  1, or 0 when the state is not
   the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *cost_head_raise __asm__("DAT_004b7094");
extern int __cdecl weighted_cost_raise(const int *scales, const int *coefficients) __asm__("FUN_0040470d");
extern int __cdecl cost_threshold_raise(int kind, int marker) __asm__("FUN_004046e1");

static int below(const unsigned int *other, const unsigned int *binding)
{
  return (int)other[20] < (int)binding[20] || ((int)other[20] == (int)binding[20] && other[10] > binding[10]);
}

int inv_cost_order_raise(const unsigned int *binding, const unsigned int *value, int *recomputed)
{
  const unsigned char *flags = (const unsigned char *)binding + 0x30;
  const unsigned int *before_previous, *start, *at, *parent = (const unsigned int *)binding[13];
  int unmoved;
  *recomputed = !(*flags & 0x28);
  if ( !(*flags & 4) || binding[20] != binding[19] )
    return 0;
  if ( *recomputed && ((int)binding[18] != weighted_cost_raise((const int *)(binding + 16), (const int *)(binding + 14))
                       || (int)binding[19] != (int)binding[18] - cost_threshold_raise(((const signed char *)binding)[0x31], 1)) )
    return 0;
  /* the backlink before: the binding's own (unmoved: still right before the value), or
     the value's (moved: the one it was linked to after the unlink; the last for 0) */
  unmoved = (const unsigned int *)binding[0] == value && (!value || (const unsigned int *)value[5] == binding);
  if ( unmoved )
    before_previous = (const unsigned int *)binding[5];
  else if ( value )
    before_previous = (const unsigned int *)value[5];
  else
    for ( before_previous = 0, at = cost_head_raise; at; at = (const unsigned int *)at[0] )
      if ( at != binding )
        before_previous = at;
  /* the walk back from the start over those below, the binding passed over (its place
     before was after them) */
  start = ((const signed char *)binding)[0x31] == 18 && (((const unsigned char *)parent)[0x30] & 4) && binding[19] == parent[20] ? (const unsigned int *)parent[5] : before_previous;
  for ( at = start; at; )
    if ( at == binding )
      at = (const unsigned int *)binding[5];
    else if ( below(at, binding) )
      at = (const unsigned int *)at[5];
    else
      break;
  if ( unmoved )
    return at == before_previous;
  return at != before_previous && (const unsigned int *)binding[5] == at && (at ? (const unsigned int *)at[0] == binding : cost_head_raise == binding);
}
