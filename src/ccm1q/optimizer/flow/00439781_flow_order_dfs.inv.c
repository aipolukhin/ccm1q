/* Inverse of flow_order_dfs (00439781), from its code: an unmarked block (flag 0x100 at +4)
   marked, its successors (by its end kind: 1 the next, 2/4/6/7 the target +0x28, 3 both,
   5 the target and the cases) visited first, then appended to the flow list
   (ccm1q_flow_append).  So the flow list's blocks after the old tail are those the visit
   reached, in its postorder (inv_flow_order_dfs_member: a state before, its old tail; the
   blocks after it unmarked before, the rest as they are: the visit made again).  1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *flow_head_dfs __asm__("DAT_004bdba0");

static const unsigned int *segment[4096];
static int segment_count, position;

static int fresh(const unsigned int *block)
{
  int k;
  for ( k = 0; k < segment_count; ++k )
    if ( segment[k] == block )
      return 1;
  return 0;
}

static int done[4096];

static int index_of(const unsigned int *block)
{
  int k;
  for ( k = 0; k < segment_count; ++k )
    if ( segment[k] == block )
      return k;
  return -1;
}

static int visit(const unsigned int *block, int depth)
{
  const unsigned int *chunk;
  int k, j;
  if ( !block || depth > 4096 )
    return depth <= 4096;
  k = index_of(block);
  if ( k < 0 || done[k] )
    return 1;   /* (marked before, or now) */
  done[k] = 1;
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
  return segment[position++] == block;
}

int inv_flow_order_dfs_member(const unsigned int *block, const unsigned int *old_tail)
{
  const unsigned int *at = old_tail ? (const unsigned int *)old_tail[17] : flow_head_dfs;
  int k;
  for ( segment_count = 0; at; at = (const unsigned int *)at[17] )
    if ( segment_count == 4096 )
      return -1;
    else
      segment[segment_count++] = at;
  for ( k = 0; k < segment_count; ++k )
    done[k] = 0;
  position = 0;
  (void)fresh;
  return visit(block, 0) && position == segment_count;
}
