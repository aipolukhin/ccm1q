/* Inverse of find_dominators (0043a1c0), from its code: every block of the list (by word 0)
   gets its ordinal (+0x3c, block_ordinal: a fresh one the list DAT_004b85f0's next entry,
   the count DAT_004bd65c one more), the set size DAT_004bd63c padded_size_b of the count,
   +0x58 0 and a new set (+0x5c, bv_new of the size): a block with predecessors (+0x60)
   and flag 2 (+5) all ones (with flag 4 at +6 only its own bit and the first block's),
   another its own bit; then sweeps till no set changes: each such block's set and-ed with
   its predecessors' sets (their +0x5c), its own bit set.  So the sets after are the
   greatest fixed point below those first ones (the sweeps from above reach it, the own
   bit being in every first set): computed again by a worklist (a block's successors
   redone when its set shrinks: the standard dataflow order) they read so.  The ordinals:
   the fresh ones (-1 before) are the j largest, j from 0 to *fresh (those j blocks along
   the list in increasing order, the index list's last j entries), the others as they
   are; the sets' words before any (new ones), +0x58 any.  1 when the state is the code's,
   0 not, -1 past the model's sizes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int set_size_dominators __asm__("DAT_004bd63c");
extern unsigned int block_count_dominators __asm__("DAT_004bd65c");
extern unsigned int block_list_dominators[2] __asm__("DAT_004b85f0");
extern unsigned int bit_masks_dominators[32] __asm__("DAT_004a1ed0");

#define BLOCKS 4096
#define POOL (1 << 20)
#define EDGES 65536
typedef struct { const unsigned int *block; int index; } Key;
static Key keys[BLOCKS];
static const unsigned int *chain[BLOCKS];
static unsigned int pool[POOL], scratch[POOL / BLOCKS], other[POOL / BLOCKS];
static int iterated[BLOCKS], queued[BLOCKS], queue[BLOCKS], first_successor[BLOCKS + 1], successors[EDGES];
static const unsigned int *tail_entries[BLOCKS];

static int by_block(const void *a, const void *b)
{
  const unsigned int *x = ((const Key *)a)->block, *y = ((const Key *)b)->block;
  return x < y ? -1 : x > y;
}

static void no_free(void *node)
{
  (void)node;
}

static int index_of(void *root, const unsigned int *block)
{
  Key key, *const *found;
  key.block = block, key.index = -1;
  found = tfind(&key, &root, by_block);
  return found ? (*found)->index : -1;
}

static unsigned int words_of(const unsigned int *vector)
{
  unsigned int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    n += vector[1];
  return n;
}

static void flatten(const unsigned int *vector, unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    memcpy(flat, vector + 2, 4 * vector[1]);
}

static int equal(const unsigned int *vector, const unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    if ( memcmp(flat, vector + 2, 4 * vector[1]) )
      return 0;
  return 1;
}

static int set_bit(unsigned int *set, unsigned int words, unsigned int bit)
{
  if ( bit >> 5 >= words )
    return 0;
  set[bit >> 5] |= bit_masks_dominators[bit & 31];
  return 1;
}

/* a predecessor chunk list's blocks (count +4, entries +8): their number, -1 past max */
static int predecessors(const unsigned int *chunk, const unsigned int **out, int max)
{
  int n = 0;
  unsigned int m;
  for ( ; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( m = 0; m < ((const unsigned short *)chunk)[2]; ++m )
      if ( n == max )
        return -1;
      else
        out[n++] = (const unsigned int *)chunk[2 + m];
  return n;
}

static const unsigned int *preds[BLOCKS];

int inv_find_dominators(const unsigned int *blocks, int *fresh)
{
  void *root = 0;
  const unsigned int *b, *chunk;
  unsigned int q, words, extent = set_size_dominators, entry_bit, count = block_count_dominators, w;
  unsigned long long low, high;
  int n = 0, k, edges = 0, head = 0, tail = 0, result = 1, j, entries, previous;
  *fresh = 0;
  if ( !blocks )
    return 1;
  if ( !inv_padded_size_b(extent, &q, &low, &high) || !inv_padded_size_b_member(count, q, low, high) )
    return 0;
  words = extent / 32 + 1;
  for ( b = blocks; b; b = (const unsigned int *)b[0] )
  {
    if ( n == BLOCKS )
      return tdestroy(root, no_free), -1;
    keys[n].block = b, keys[n].index = n, chain[n] = b;
    if ( !tsearch(&keys[n], &root, by_block) )
      return tdestroy(root, no_free), -1;
    ++n;
  }
  if ( (unsigned long long)n * words > POOL || words > POOL / BLOCKS )
    return tdestroy(root, no_free), -1;
  /* the first sets */
  entry_bit = blocks[15];
  for ( k = 0; k < n; ++k )
  {
    unsigned int *set = pool + (unsigned int)k * words;
    b = chain[k];
    if ( b[22] || words_of((const unsigned int *)b[23]) != words )
      result = 0;
    iterated[k] = b[24] && (((const unsigned char *)b)[5] & 2);
    if ( iterated[k] && !(((const unsigned char *)b)[6] & 4) )
      memset(set, 0xff, 4 * words), set[words - 1] = (1u << (extent & 31)) - 1;
    else
    {
      memset(set, 0, 4 * words);
      if ( !set_bit(set, words, b[15]) || (iterated[k] && !set_bit(set, words, entry_bit)) )
        result = 0;
    }
  }
  if ( !result )
    return tdestroy(root, no_free), 0;
  /* the successors (in the list) of each block, of the iterated ones' predecessors */
  memset(first_successor, 0, sizeof(int) * (unsigned int)(n + 1));
  for ( k = 0; k < n; ++k )
  {
    int c = iterated[k] ? predecessors((const unsigned int *)chain[k][24], preds, BLOCKS) : 0, m, i;
    if ( c < 0 )
      return tdestroy(root, no_free), -1;
    for ( m = 0; m < c; ++m )
      if ( (i = index_of(root, preds[m])) >= 0 )
        ++first_successor[i + 1], ++edges;
  }
  if ( edges > EDGES )
    return tdestroy(root, no_free), -1;
  for ( k = 0; k < n; ++k )
    first_successor[k + 1] += first_successor[k];
  memcpy(queue, first_successor, sizeof(int) * (unsigned int)n);   /* (fill positions) */
  for ( k = 0; k < n; ++k )
  {
    int c = iterated[k] ? predecessors((const unsigned int *)chain[k][24], preds, BLOCKS) : 0, m, i;
    for ( m = 0; m < c; ++m )
      if ( (i = index_of(root, preds[m])) >= 0 )
        successors[queue[i]++] = k;
  }
  /* the worklist: the iterated blocks in the list's order, a block's iterated successors
     again when its set shrinks */
  for ( k = 0; k < n; ++k )
    if ( (queued[k] = iterated[k]) )
      queue[tail++ % BLOCKS] = k;
  while ( head != tail )
  {
    unsigned int *set;
    int c, m;
    k = queue[head++ % BLOCKS], queued[k] = 0, set = pool + (unsigned int)k * words;
    memcpy(scratch, set, 4 * words);
    c = predecessors((const unsigned int *)chain[k][24], preds, BLOCKS);
    for ( m = 0; m < c; ++m )
    {
      int i = index_of(root, preds[m]);
      const unsigned int *from = other;
      if ( i >= 0 )
        from = pool + (unsigned int)i * words;
      else if ( words_of((const unsigned int *)preds[m][23]) != words )
        return tdestroy(root, no_free), 0;
      else
        flatten((const unsigned int *)preds[m][23], other);
      for ( w = 0; w < words; ++w )
        scratch[w] &= from[w];
    }
    set_bit(scratch, words, chain[k][15]);
    if ( memcmp(scratch, set, 4 * words) )
    {
      int s;
      memcpy(set, scratch, 4 * words);
      for ( s = first_successor[k]; s < first_successor[k + 1]; ++s )
        if ( !queued[successors[s]] )
          queued[successors[s]] = 1, queue[tail++ % BLOCKS] = successors[s];
    }
  }
  for ( k = 0; k < n && result; ++k )
    result = equal((const unsigned int *)chain[k][23], pool + (unsigned int)k * words);
  /* the fresh ordinals: the index list's last entries the blocks of the largest ordinals,
     along the list in increasing order */
  for ( entries = 0, chunk = (const unsigned int *)block_list_dominators[0]; chunk; chunk = (const unsigned int *)chunk[0] )
    entries += ((const unsigned short *)chunk)[2];
  for ( k = 0, chunk = (const unsigned int *)block_list_dominators[0]; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    int c = ((const unsigned short *)chunk)[2], e;
    for ( e = 0; e < c; ++e, ++k )
      if ( k >= entries - n )
        tail_entries[k - (entries - n > 0 ? entries - n : 0)] = (const unsigned int *)chunk[2 + e];
  }
  for ( j = 0, previous = n; j < n && j < entries && (unsigned int)j < count; ++j )
  {
    const unsigned int *e = tail_entries[(entries < n ? entries : n) - 1 - j];
    int i = index_of(root, e);
    if ( i < 0 || i >= previous || e[15] != count - 1 - (unsigned int)j )
      break;
    previous = i;
  }
  *fresh = j;
  tdestroy(root, no_free);
  return result;
}
