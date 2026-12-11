/* Inverse of rd_solve (0046d6a7), from its code: along the flow chain (DAT_004bdba4, by
   +0x40) every block the filter takes (DAT_004b8c24; none: every block) has its in and
   out sets (+0x64, +0x68: bv_new of DAT_004bd664 when missing, the in cleared under
   opt_5b), its out a copy of its +0x6c; then sweeps (opt_5b: a dump of each, 0046da71)
   till no out changes: each one's in cleared (for the chain's first all bits below
   DAT_004bd658), or-ed with its predecessors' (+0x60 chunks) outs, its out the in without
   +0x70, with +0x6c.  So the sets after are the least fixed point above those first ones
   (the sweeps from below reach it): computed again by a worklist (a block's successors
   redone when its out grows: the standard dataflow order) they read so, each in the last
   sweep's (its predecessors' outs final then).  The sets' words before any (cleared or
   new: the ways not told apart).  1 when the state is the code's, 0 not, -1 past the
   model's sizes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *flow_tail_rd __asm__("DAT_004bdba4");
extern unsigned int entry_bits_rd __asm__("DAT_004bd658");
extern int (__cdecl *filter_rd)(int) __asm__("DAT_004b8c24");
extern unsigned int bit_masks_rd[32] __asm__("DAT_004a1ed0");

#define BLOCKS 4096
#define POOL (1 << 20)
#define EDGES 65536
typedef struct { const unsigned int *block; int index; } Key;
static Key keys[BLOCKS];
static const unsigned int *chain[BLOCKS], *preds[BLOCKS];
static unsigned int ins[POOL], outs[POOL], scratch[POOL / BLOCKS], other[POOL / BLOCKS], minus[POOL / BLOCKS], plus[POOL / BLOCKS];
static int queued[BLOCKS], queue[BLOCKS], first_successor[BLOCKS + 1], successors[EDGES];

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

int inv_rd_solve(void)
{
  void *root = 0;
  const unsigned int *b;
  unsigned int words = 0, w, bit;
  int n = 0, k, edges = 0, head = 0, tail = 0, result = 1;
  for ( b = flow_tail_rd; b; b = (const unsigned int *)b[16] )
    if ( !filter_rd || filter_rd((int)b) )
    {
      if ( n == BLOCKS )
        return tdestroy(root, no_free), -1;
      keys[n].block = b, keys[n].index = n, chain[n] = b;
      if ( !tsearch(&keys[n], &root, by_block) )
        return tdestroy(root, no_free), -1;
      if ( !n )
        words = words_of((const unsigned int *)b[25]);
      ++n;
    }
  if ( !n )
    return 1;
  if ( (unsigned long long)n * words > POOL || words > POOL / BLOCKS )
    return tdestroy(root, no_free), -1;
  for ( k = 0; k < n; ++k )
  {
    b = chain[k];
    if ( words_of((const unsigned int *)b[25]) != words || words_of((const unsigned int *)b[26]) != words || words_of((const unsigned int *)b[27]) != words
         || words_of((const unsigned int *)b[28]) != words )
      return tdestroy(root, no_free), 0;
    memset(ins + (unsigned int)k * words, 0, 4 * words), flatten((const unsigned int *)b[27], outs + (unsigned int)k * words);
  }
  /* the successors (taken by the filter) of each */
  memset(first_successor, 0, sizeof(int) * (unsigned int)(n + 1));
  for ( k = 0; k < n; ++k )
  {
    int c = predecessors((const unsigned int *)chain[k][24], preds, BLOCKS), m, i;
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
  memcpy(queue, first_successor, sizeof(int) * (unsigned int)n);
  for ( k = 0; k < n; ++k )
  {
    int c = predecessors((const unsigned int *)chain[k][24], preds, BLOCKS), m, i;
    for ( m = 0; m < c; ++m )
      if ( (i = index_of(root, preds[m])) >= 0 )
        successors[queue[i]++] = k;
  }
  for ( k = 0; k < n; ++k )
    queued[k] = 1, queue[tail++ % BLOCKS] = k;
  while ( head != tail )
  {
    unsigned int *in, *out;
    int c, m;
    k = queue[head++ % BLOCKS], queued[k] = 0, in = ins + (unsigned int)k * words, out = outs + (unsigned int)k * words, b = chain[k];
    memset(in, 0, 4 * words);
    if ( b == flow_tail_rd )
      for ( bit = 0; bit < entry_bits_rd; ++bit )
        if ( bit >> 5 >= words )
          return tdestroy(root, no_free), 0;
        else
          in[bit >> 5] |= bit_masks_rd[bit & 31];
    c = predecessors((const unsigned int *)b[24], preds, BLOCKS);
    for ( m = 0; m < c; ++m )
    {
      int i = index_of(root, preds[m]);
      const unsigned int *from = other;
      if ( i >= 0 )
        from = outs + (unsigned int)i * words;
      else if ( words_of((const unsigned int *)preds[m][26]) != words )
        return tdestroy(root, no_free), 0;
      else
        flatten((const unsigned int *)preds[m][26], other);
      for ( w = 0; w < words; ++w )
        in[w] |= from[w];
    }
    flatten((const unsigned int *)b[28], minus), flatten((const unsigned int *)b[27], plus);
    for ( w = 0; w < words; ++w )
      scratch[w] = (in[w] & ~minus[w]) | plus[w];
    if ( memcmp(scratch, out, 4 * words) )
    {
      int s;
      memcpy(out, scratch, 4 * words);
      for ( s = first_successor[k]; s < first_successor[k + 1]; ++s )
        if ( !queued[successors[s]] )
          queued[successors[s]] = 1, queue[tail++ % BLOCKS] = successors[s];
    }
  }
  for ( k = 0; k < n && result; ++k )
    result = equal((const unsigned int *)chain[k][25], ins + (unsigned int)k * words) && equal((const unsigned int *)chain[k][26], outs + (unsigned int)k * words);
  tdestroy(root, no_free);
  return result;
}
