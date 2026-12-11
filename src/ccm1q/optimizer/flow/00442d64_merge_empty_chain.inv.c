/* Inverse of merge_empty_chain (00442d64), from its code: from the block along empty blocks
   (is_empty_fall_block with a next: word 0; is_empty_jump_block: its target +0x28), each
   flagged 0x100 (+4), till a block not empty or flagged: the end (the value); the block one
   predecessor less (add_predecessors -1), its labels moved to the end (move_labels, with
   bb_aire's pending ones); then again from the block, each one's flag cleared: a fall
   step's next, a jump step's target one predecessor less and the jump retargeted to the
   end (set_jump_target: the end one more), each next block's labels moved to the end, while
   the next block is flagged (the poll counter DAT_004bedc0 counted, poll_break at 50).  So
   a candidate before (the chain from the block to the end with each step's kind, every
   source's actions in order and pending labels, the end's head, the chain's predecessor
   counts) is a member when the walk made again on it leaves the state now: each source's
   other actions its list, its labels flagged 0x80000 and the end's first actions (the last
   source's first: each source's labels, then its pending ones), then the end's head
   before; the jumps' targets the end, the flags cleared, the counts so; the value the end
   (inv_merge_empty_chain_member: 1, or 0).  The jumps' targets before are not kept (the
   chain is the candidate's); the labels' places among the other actions neither. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int fresh_pending(const unsigned int *action)
{
  return ((const unsigned char *)action)[21] == 5 && !action[3] && !action[4] && ((const unsigned char *)action)[20] == 4;
}

typedef struct { const unsigned int *block; int delta; } Delta;

static int by_block(const void *a, const void *b)
{
  const unsigned int *x = ((const Delta *)a)->block, *y = ((const Delta *)b)->block;
  return x < y ? -1 : x > y;
}

static void no_free(void *node)
{
  (void)node;
}

int inv_merge_empty_chain_member(const unsigned int *block, const unsigned int *value, const InvEmptyChain *before)
{
  static Delta deltas[4096];
  const unsigned int *end = before->chain[before->steps], *at, *previous;
  void *root = 0;
  int s, k, offset, jumps = 0, result = 1, d = 0;
  if ( value != end || before->chain[0] != block || before->steps + 1 > 4096 )
    return 0;
  /* the sources (the block, then each step's next) but the end: their others their list */
  for ( s = 0, offset = 0; s <= before->steps; offset += before->list_counts[s++] )
  {
    const unsigned int *source = before->chain[s], *const *list = before->lists + offset;
    if ( source == end )
      continue;
    at = *(const unsigned int *const *)(source + 4), previous = 0;
    for ( k = 0; k < before->list_counts[s]; ++k )
    {
      const unsigned int *action = list[k];
      if ( ((const unsigned char *)action)[21] == 5 )
      {
        if ( !(((const unsigned int *)action[6])[2] & 0x80000) )
          return 0;
        continue;
      }
      if ( at != action || (const unsigned int *)action[1] != previous )
        return 0;
      previous = action, at = (const unsigned int *)action[0];
    }
    if ( at || (const unsigned int *)source[5] != previous )
      return 0;
    if ( (((const unsigned char *)source)[36] == 2 || ((const unsigned char *)source)[36] == 7) && source[11] )
      return 0;
  }
  /* the end's list: the last source's labels and pending ones first, then the head before */
  at = (const unsigned int *)end[4], previous = 0;
  for ( s = before->steps, offset = 0, k = 0; k < before->steps; ++k )
    offset += before->list_counts[k];
  for ( ; s >= 0; offset -= s ? before->list_counts[s - 1] : 0, --s )
  {
    const unsigned int *const *list = before->lists + offset;
    if ( before->chain[s] == end )
      continue;
    for ( k = 0; k < before->list_counts[s]; ++k )
      if ( ((const unsigned char *)list[k])[21] == 5 )
      {
        if ( at != list[k] || (const unsigned int *)at[1] != previous )
          return 0;
        previous = at, at = (const unsigned int *)at[0];
      }
    for ( k = 0; k < before->pending[s]; ++k, previous = at, at = (const unsigned int *)at[0] )
      if ( !at || !fresh_pending(at) )
        return 0;
  }
  if ( at != before->head_before )
    return 0;
  if ( previous && (at ? (const unsigned int *)at[1] != previous : (const unsigned int *)end[5] != previous) )
    return 0;
  /* the steps: the jumps retargeted, the flags cleared; the counts by their deltas */
  for ( s = 0; s < before->steps; ++s )
  {
    const unsigned int *b = before->chain[s];
    if ( b[1] & 0x100 )
      return 0;
    if ( before->jumps[s] ? (const unsigned int *)b[10] != end : (const unsigned int *)b[0] != before->chain[s + 1] )
      return 0;
  }
  for ( s = 0; s <= before->steps && result == 1; ++s )
  {
    Delta *const *found;
    deltas[d].block = before->chain[s], deltas[d].delta = 0;
    if ( !(found = tsearch(&deltas[d], &root, by_block)) )
      result = -1;
    else if ( *found == &deltas[d] )
      ++d;
  }
  for ( s = 0; s < before->steps && result == 1; ++s )
    if ( before->jumps[s] )
    {
      Delta key, *const *target;
      key.block = before->chain[s + 1];
      target = tfind(&key, &root, by_block);
      --(*target)->delta, ++jumps;
    }
  if ( result == 1 )
  {
    Delta key, *const *found;
    key.block = block, found = tfind(&key, &root, by_block), --(*found)->delta;
    key.block = end, found = tfind(&key, &root, by_block), (*found)->delta += jumps;
    for ( s = 0; s <= before->steps && result == 1; ++s )
    {
      key.block = before->chain[s], found = tfind(&key, &root, by_block);
      if ( (int)before->chain[s][2] != (int)before->counts_before[s] + (*found)->delta )
        result = 0;
    }
  }
  tdestroy(root, no_free);
  return result;
}
