/* Inverse of find_dfst (00439650), from its code: the counter (DAT_004b81c0) the number of
   blocks, their marks 0x100 cleared, the flow list emptied; flow_order_dfs of the first; the
   blocks not reached appended in order (ccm1q_flow_append); the marks cleared; a counter
   left nonzero the template error.  So the flow list after is the visit's postorder from
   the first, then the rest in block order, the ordinals (+0x48) the count down to 1, every
   mark clear (the marks and the list before any): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *flow_head_dfst __asm__("DAT_004bdba0");
extern unsigned int *flow_tail_dfst __asm__("DAT_004bdba4");
extern unsigned int flow_ordinal_dfst __asm__("DAT_004b81c0");

static const unsigned int *blocks[4096], *order[4096];
static unsigned char seen[4096];
static int count, placed;

static int index_of(const unsigned int *block)
{
  int k;
  for ( k = 0; k < count; ++k )
    if ( blocks[k] == block )
      return k;
  return -1;
}

static int visit(const unsigned int *block, int depth)
{
  const unsigned int *chunk;
  int k, j;
  if ( !block )
    return 1;
  if ( depth > 4096 || (k = index_of(block)) < 0 )
    return 0;
  if ( seen[k] )
    return 1;
  seen[k] = 1;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 1: if ( !visit((const unsigned int *)block[0], depth + 1) ) return 0; break;
    case 2: case 4: case 6: case 7: if ( !visit((const unsigned int *)block[10], depth + 1) ) return 0; break;
    case 3: if ( !visit((const unsigned int *)block[10], depth + 1) || !visit((const unsigned int *)block[0], depth + 1) ) return 0; break;
    case 5:
      if ( !visit((const unsigned int *)block[10], depth + 1) )
        return 0;
      for ( chunk = *(const unsigned int *const *)((const unsigned char *)block[13] + 4); chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < (int)chunk[1]; ++j )
          if ( !visit((const unsigned int *)chunk[2 * j + 3], depth + 1) )
            return 0;
      break;
  }
  order[placed++] = block;
  return 1;
}

int inv_find_dfst(const unsigned int *first)
{
  const unsigned int *block, *at;
  int k;
  for ( count = 0, block = first; block; block = (const unsigned int *)block[0] )
    if ( count == 4096 )
      return -1;
    else
      blocks[count] = block, seen[count++] = 0;
  placed = 0;
  if ( first && !visit(first, 0) )
    return 0;
  for ( k = 0; k < count; ++k )
    if ( !seen[k] )
      order[placed++] = blocks[k];
  for ( k = 0, at = flow_head_dfst; k < placed; ++k, at = (const unsigned int *)at[17] )
    if ( at != order[k] || at[18] != (unsigned int)(count - k) || (at[1] & 0x100) )
      return 0;
  return !at && flow_ordinal_dfst == 0 && (count ? flow_tail_dfst == order[count - 1] : !flow_tail_dfst);
}
