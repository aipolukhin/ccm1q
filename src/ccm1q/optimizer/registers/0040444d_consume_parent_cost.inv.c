/* Inverse of consume_parent_cost (0040444d), from its code: the binding's cost parent
   (+0x34) unless its flags (+0x30) have 1: its counts (+0x38, +0x3c) less the consumed
   ones, its score (+0x48) weighted_cost of its scales and counts, its surplus (+0x4c, and
   +0x50) the score less cost_threshold(kind, 1), moved down (cost_order_lower: its value
   not kept); a kind-18 parent consumes from its own parent the same way.  So the chain of
   parents walked gives, per parent: its counts before the after's plus the consumed ones;
   its score and surplus before any (recounted: they must read so now); the order before:
   a state (each parent's backlink before the call, its surplus before its recount) is a
   member when the order rebuilt from it, the moves made again in turn, is the order now
   (inv_consume_parent_cost_member: the family by membership).  The parents (levels[]),
   their number, -1 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *cost_head_consume __asm__("DAT_004b7094");
extern int __cdecl weighted_cost_consume(const int *scales, const int *coefficients) __asm__("FUN_0040470d");
extern int __cdecl cost_threshold_consume(int kind, int marker) __asm__("FUN_004046e1");

int inv_consume_parent_cost(const unsigned int *binding, int first, int second, InvRunFamily *levels, int max)
{
  const unsigned int *parent = (const unsigned int *)binding[13];
  int n = 0;
  (void)first, (void)second;
  for ( ; parent && !(((const unsigned char *)parent)[0x30] & 1); binding = parent, parent = (const unsigned int *)parent[13] )
  {
    if ( n == max || (int)parent[18] != weighted_cost_consume((const int *)(parent + 16), (const int *)(parent + 14))
         || (int)parent[19] != (int)parent[18] - cost_threshold_consume(((const signed char *)parent)[0x31], 1) || parent[20] != parent[19] )
      return -1;
    levels[n++].binding = parent;
    if ( ((const signed char *)parent)[0x31] != 18 )
      break;
  }
  return n;
}

/* a before state of the chain (each level's backlink before the call, its surplus +0x50
   before its recount) in the family: the order before rebuilt (the order now without the
   levels, each put back after its backlink), the moves made again in turn (each from its
   place down past the ones above it, the later levels with their surplus before), the
   order then the order now; 1, or 0 (-1 for an order over 4096) */
int inv_consume_parent_cost_member(const InvRunFamily *levels, int n, const unsigned int *const *places, const int *surpluses_before)
{
  static const unsigned int *order[4096], *now[4096];
  const unsigned int *at;
  int count = 0, total = 0, l, k, put, placed[16] = {0};
  if ( n > 16 )
    return -1;
  for ( at = cost_head_consume; at; at = (const unsigned int *)at[0] )
  {
    int level = 0;
    if ( total == 4096 )
      return -1;
    now[total++] = at;
    for ( k = 0; k < n; ++k )
      level |= levels[k].binding == at;
    if ( !level )
      order[count++] = at;
  }
  /* the levels back after their backlinks (a level's own backlink a level put first) */
  for ( put = 0; put < n; )
  {
    int progress = 0;
    for ( l = 0; l < n; ++l )
    {
      int index = -1, wait = 0;
      if ( placed[l] )
        continue;
      for ( k = 0; k < n; ++k )
        wait |= !placed[k] && k != l && levels[k].binding == places[l];
      if ( wait )
        continue;
      if ( places[l] )
      {
        for ( k = 0; k < count && index < 0; ++k )
          if ( order[k] == places[l] )
            index = k;
        if ( index < 0 )
          return 0;
      }
      memmove(order + index + 2, order + index + 1, sizeof(order[0]) * (unsigned int)(count - index - 1));
      order[index + 1] = levels[l].binding, ++count, placed[l] = 1, ++put, progress = 1;
    }
    if ( !progress )
      return 0;
  }
  /* the moves again: level l down past the ones above it */
  for ( l = 0; l < n; ++l )
  {
    const unsigned int *node = levels[l].binding;
    int index = 0, last;
    while ( order[index] != node )
      ++index;
    for ( last = index; last + 1 < count; ++last )
    {
      const unsigned int *other = order[last + 1];
      int surplus = (int)other[20];
      for ( k = l + 1; k < n; ++k )
        if ( levels[k].binding == other )
          surplus = surpluses_before[k];
      if ( !(surplus > (int)node[20] || (surplus == (int)node[20] && other[10] > node[10])) )
        break;
    }
    memmove(order + index, order + index + 1, sizeof(order[0]) * (unsigned int)(last - index));
    order[last] = node;
  }
  return count == total && !memcmp(order, now, sizeof(order[0]) * (unsigned int)total);
}
