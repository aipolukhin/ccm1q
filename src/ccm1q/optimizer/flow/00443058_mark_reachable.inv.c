/* Inverse of mark_reachable (00443058), from its code: an unmarked block (flag 0x200)
   marked and its successors (as flow_order_dfs's; another end kind the template error)
   visited.  So a state before (the marks of a set of blocks) is a member when the visit
   made again from the block over it marks exactly the blocks marked now
   (inv_mark_reachable_member: the blocks and their marks before). */
#include "ccm1q_raw.h"
#include "inverse.h"

static const unsigned int *const *blocks_marks;
static unsigned char *marks;
static int marks_count;

static int find(const unsigned int *block)
{
  int k;
  for ( k = 0; k < marks_count; ++k )
    if ( blocks_marks[k] == block )
      return k;
  return -1;
}

static int visit(const unsigned int *block, int depth)
{
  const unsigned int *chunk;
  int k, j;
  if ( !block )
    return 1;
  if ( depth > 4096 || (k = find(block)) < 0 )
    return 0;
  if ( marks[k] )
    return 1;
  marks[k] = 1;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 1: return visit((const unsigned int *)block[0], depth + 1);
    case 2: case 4: case 6: case 7: return visit((const unsigned int *)block[10], depth + 1);
    case 3: return visit((const unsigned int *)block[0], depth + 1) && visit((const unsigned int *)block[10], depth + 1);
    case 5:
      if ( !visit((const unsigned int *)block[10], depth + 1) )
        return 0;
      for ( chunk = *(const unsigned int *const *)((const unsigned char *)block[13] + 4); chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < (int)chunk[1]; ++j )
          if ( !visit((const unsigned int *)chunk[2 * j + 3], depth + 1) )
            return 0;
      return 1;
  }
  return 0;   /* (the template error) */
}

int inv_mark_reachable_member(const unsigned int *block, const unsigned int *const *blocks, const unsigned char *marks_before, int count)
{
  static unsigned char copy[4096];
  int k;
  if ( count > 4096 )
    return -1;
  memcpy(copy, marks_before, (unsigned int)count);
  blocks_marks = blocks, marks = copy, marks_count = count;
  if ( !visit(block, 0) )
    return 0;
  for ( k = 0; k < count; ++k )
    if ( copy[k] != ((((const unsigned char *)blocks[k])[5] & 2) != 0) )
      return 0;
  return 1;
}
