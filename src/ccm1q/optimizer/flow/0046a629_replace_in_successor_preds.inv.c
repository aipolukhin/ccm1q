/* Inverse of replace_in_successor_preds (0046a629), from its code: by the new block's end
   kind (+0x24), its successors' predecessor chunks get the old block replaced by it
   (rpl_pred: the first entry of it): 1 the fall-through (word 0); 2, 4, 6, 7 the target
   (+0x28); 3 both; 5 the target and every case's (+0x34's list, by word 0: a count +4, pairs
   from +8, the targets their second words).  So a state before (each successor's entries,
   inv_replace_in_successor_preds_member: the successors in call order, their chunks' entries
   flat) is a member when the replacements made again on copies give the entries now: 1, or
   0 (-1 past the model's bounds). */
#include "ccm1q_raw.h"
#include "inverse.h"

#define SUCCESSORS 256
static const unsigned char *successors[SUCCESSORS];
static int successor_count;

static void add_successor(const unsigned char *block)
{
  if ( successor_count < SUCCESSORS )
    successors[successor_count++] = block;
}

/* the successors in call order */
int inv_replace_in_successor_preds_calls(const unsigned int *block, const unsigned char ***calls)
{
  const unsigned int *chunk;
  int j;
  successor_count = 0;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 1: add_successor((const unsigned char *)block[0]); break;
    case 2: case 4: case 6: case 7: add_successor((const unsigned char *)block[10]); break;
    case 3: add_successor((const unsigned char *)block[10]), add_successor((const unsigned char *)block[0]); break;
    case 5:
      add_successor((const unsigned char *)block[10]);
      for ( chunk = *(const unsigned int *const *)((const unsigned char *)block[13] + 4); chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < (int)chunk[1]; ++j )
          add_successor((const unsigned char *)chunk[2 * j + 3]);
      break;
  }
  *calls = successors;
  return successor_count >= SUCCESSORS ? -1 : successor_count;
}

int inv_replace_in_successor_preds_member(const unsigned int *old, const unsigned int *block, const unsigned char *const *distinct, const unsigned int *const *before, const int *counts,
                                          int distinct_count)
{
  static unsigned int entries[SUCCESSORS][256];
  const unsigned char **calls;
  int n = inv_replace_in_successor_preds_calls(block, &calls), k, d;
  if ( n < 0 || distinct_count > SUCCESSORS )
    return -1;
  for ( d = 0; d < distinct_count; ++d )
  {
    if ( counts[d] > 256 )
      return -1;
    memcpy(entries[d], before[d], 4u * (unsigned int)counts[d]);
  }
  for ( k = 0; k < n; ++k )
  {
    int e;
    if ( !calls[k] )
      continue;
    for ( d = 0; d < distinct_count && distinct[d] != calls[k]; ++d )
      ;
    if ( d == distinct_count )
      return 0;
    for ( e = 0; e < counts[d] && entries[d][e] != (unsigned int)old; ++e )
      ;
    if ( e == counts[d] )
      return 0;   /* (not found: the template error) */
    entries[d][e] = (unsigned int)block;
  }
  for ( d = 0; d < distinct_count; ++d )
  {
    const unsigned int *chunk;
    int e = 0;
    unsigned int j;
    for ( chunk = *(const unsigned int *const *)(distinct[d] + 96); chunk; chunk = (const unsigned int *)chunk[0] )
      for ( j = 0; j < *(const unsigned short *)(chunk + 1); ++j, ++e )
        if ( e >= counts[d] || chunk[2 + j] != entries[d][e] )
          return 0;
    if ( e != counts[d] )
      return 0;
  }
  return 1;
}
