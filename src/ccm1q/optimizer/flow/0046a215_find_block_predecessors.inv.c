/* Inverse of find_block_predecessors (0046a215), from its code: every block's predecessor
   chunks (+0x60) freed (free_pred_chunk) and the list emptied; then each block in order
   added to its successors' lists (add_predecessor: the fall-through, the target, both, or
   the target and the cases by its end kind; once each).  So the lists after are those
   additions made again in order (5 to a chunk); the chunks before lost (on the free list):
   1 when every list reads so, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

static const unsigned int *blocks[4096];
static unsigned int lists[4096][64];
static int list_counts[4096], count;

static int add(const unsigned int *successor, const unsigned int *predecessor)
{
  int k, j;
  if ( !successor )
    return 1;
  for ( k = 0; k < count && blocks[k] != successor; ++k )
    ;
  if ( k == count )
    return 0;
  for ( j = 0; j < list_counts[k]; ++j )
    if ( lists[k][j] == (unsigned int)predecessor )
      return 1;
  if ( list_counts[k] == 64 )
    return 0;
  lists[k][list_counts[k]++] = (unsigned int)predecessor;
  return 1;
}

int inv_find_block_predecessors(const unsigned int *first)
{
  const unsigned int *block, *chunk;
  int k, j;
  for ( count = 0, block = first; block; block = (const unsigned int *)block[0] )
    if ( count == 4096 )
      return -1;
    else
      list_counts[count] = 0, blocks[count++] = block;
  for ( k = 0; k < count; ++k )
  {
    block = blocks[k];
    switch ( ((const unsigned char *)block)[36] )
    {
      case 1: if ( !add((const unsigned int *)block[0], block) ) return 0; break;
      case 2: case 4: case 6: case 7: if ( !add((const unsigned int *)block[10], block) ) return 0; break;
      case 3: if ( !add((const unsigned int *)block[10], block) || !add((const unsigned int *)block[0], block) ) return 0; break;
      case 5:
        if ( !add((const unsigned int *)block[10], block) )
          return 0;
        for ( chunk = *(const unsigned int *const *)((const unsigned char *)block[13] + 4); chunk; chunk = (const unsigned int *)chunk[0] )
          for ( j = 0; j < (int)chunk[1]; ++j )
            if ( !add((const unsigned int *)chunk[2 * j + 3], block) )
              return 0;
        break;
    }
  }
  for ( k = 0; k < count; ++k )
  {
    int e = 0;
    for ( chunk = (const unsigned int *)blocks[k][24]; chunk; chunk = (const unsigned int *)chunk[0] )
      for ( j = 0; j < *(const unsigned short *)(chunk + 1); ++j, ++e )
        if ( e >= list_counts[k] || chunk[2 + j] != lists[k][e] )
          return 0;
    if ( e != list_counts[k] )
      return 0;
  }
  return 1;
}
