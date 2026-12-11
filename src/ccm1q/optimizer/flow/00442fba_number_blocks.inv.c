/* Inverse of number_blocks (00442fba), from its code: the blocks (by word 0) numbered from 0
   (+0x38), their flags 0x200 and 0x40000 cleared; the first's reach marked (mark_reachable),
   then each block flagged 0x20 flagged 0x40000 and its reach marked.  So the numbers read so,
   0x40000 exactly the 0x20 blocks', 0x200 exactly the blocks reached from the first and from
   them (the visit made again); the bits before any.  1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

static const unsigned int *blocks[4096];
static unsigned char reached[4096];
static int count;

static int index_of(const unsigned int *block)
{
  int k;
  for ( k = 0; k < count; ++k )
    if ( blocks[k] == block )
      return k;
  return -1;
}

static int reach(const unsigned int *block, int depth)
{
  const unsigned int *chunk;
  int k, j;
  if ( !block )
    return 1;
  if ( depth > 4096 || (k = index_of(block)) < 0 )
    return 0;
  if ( reached[k] )
    return 1;
  reached[k] = 1;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 1: return reach((const unsigned int *)block[0], depth + 1);
    case 2: case 4: case 6: case 7: return reach((const unsigned int *)block[10], depth + 1);
    case 3: return reach((const unsigned int *)block[0], depth + 1) && reach((const unsigned int *)block[10], depth + 1);
    case 5:
      if ( !reach((const unsigned int *)block[10], depth + 1) )
        return 0;
      for ( chunk = *(const unsigned int *const *)((const unsigned char *)block[13] + 4); chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < (int)chunk[1]; ++j )
          if ( !reach((const unsigned int *)chunk[2 * j + 3], depth + 1) )
            return 0;
      return 1;
  }
  return 0;
}

int inv_number_blocks(const unsigned int *first)
{
  const unsigned int *block;
  int k;
  for ( count = 0, block = first; block; block = (const unsigned int *)block[0] )
    if ( count == 4096 )
      return -1;
    else
      blocks[count] = block, reached[count++] = 0;
  if ( first && !reach(first, 0) )
    return 0;
  for ( k = 0; k < count; ++k )
  {
    if ( blocks[k][14] != (unsigned int)k || ((blocks[k][1] & 0x40000) != 0) != ((blocks[k][1] & 0x20) != 0) )
      return 0;
    if ( (blocks[k][1] & 0x20) && !reach(blocks[k], 0) )
      return 0;
  }
  for ( k = 0; k < count; ++k )
    if ( ((blocks[k][1] & 0x200) != 0) != reached[k] )
      return 0;
  return 1;
}
