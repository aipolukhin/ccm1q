/* Inverse of lv_solve (00457570), from its code: along the flow chain (DAT_004bdba4, by
   +0x40) every block the filter takes (DAT_004b8748; none: every block) has its in and out
   sets (+0x74, +0x78: cleared, or bv_new of DAT_004bd640 when missing); then sweeps along
   the reverse chain (DAT_004bdba0, by +0x44; opt_5b: a dump of each, 00457a10) till no in
   changes: each one's out by its branch marker (+0x24): 0 none, 1 its next's in (+0; no
   next: none), 2/4/6/7 its target's (+0x28), 3 the target's and the next's, 5 the
   target's and those of its table's targets (+0x34: chunks at +4, each a count +4 and
   targets every 8 bytes from +0xc), another left; its in the out without +0x80, with
   +0x7c.  So the sets after are the least fixed point above none (the sweeps from below
   reach it): computed again by a worklist (a block's predecessors redone when its in
   grows: the standard dataflow order) they read so, each out the last sweep's; a block of
   the first chain only none.  The sets' words before any (cleared or new: the ways not
   told apart).  1 when the state is the code's, 0 not, -1 past the model's sizes (or a
   block of the reverse chain only: its sets before kept, not followed). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *flow_tail_lv __asm__("DAT_004bdba4");
extern unsigned int *flow_head_lv __asm__("DAT_004bdba0");
extern int (__cdecl *filter_lv)(int) __asm__("DAT_004b8748");

#define BLOCKS 4096
#define POOL (1 << 20)
#define EDGES 65536
typedef struct { const unsigned int *block; int index; } Key;
static Key keys[BLOCKS], first_keys[BLOCKS];
static const unsigned int *chain[BLOCKS], *first_chain[BLOCKS], *targets[EDGES];
static unsigned int ins[POOL], outs[POOL], scratch[POOL / BLOCKS], other[POOL / BLOCKS], minus[POOL / BLOCKS], plus[POOL / BLOCKS];
static int queued[BLOCKS], queue[BLOCKS], first_predecessor[BLOCKS + 1], predecessors[EDGES];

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

static int is_zero(const unsigned int *vector)
{
  unsigned int w;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    for ( w = 0; w < vector[1]; ++w )
      if ( vector[2 + w] )
        return 0;
  return 1;
}

/* the blocks whose ins the out reads, by the branch marker: their number, -1 past max */
static int successors_of(const unsigned int *block, const unsigned int **out, int max)
{
  const unsigned int *chunk;
  int n = 0, m;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 1:
      if ( block[0] )
        out[n++] = (const unsigned int *)block[0];
      break;
    case 2: case 4: case 6: case 7:
      out[n++] = (const unsigned int *)block[10];
      break;
    case 3:
      out[n++] = (const unsigned int *)block[10];
      if ( block[0] )
        out[n++] = (const unsigned int *)block[0];
      break;
    case 5:
      out[n++] = (const unsigned int *)block[10];
      for ( chunk = (const unsigned int *)((const unsigned int *)block[13])[1]; chunk; chunk = (const unsigned int *)chunk[0] )
        for ( m = 0; m < (int)chunk[1]; ++m )
          if ( n == max )
            return -1;
          else
            out[n++] = (const unsigned int *)chunk[3 + 2 * m];
      break;
  }
  return n;
}

int inv_lv_solve(void)
{
  void *root = 0, *first_root = 0;
  const unsigned int *b;
  unsigned int words = 0, w;
  int n = 0, first_n = 0, k, edges = 0, head = 0, tail = 0, result = 1;
#define FAIL(value) return tdestroy(root, no_free), tdestroy(first_root, no_free), (value)
  for ( b = flow_tail_lv; b; b = (const unsigned int *)b[16] )
    if ( !filter_lv || filter_lv((int)b) )
    {
      if ( first_n == BLOCKS )
        FAIL(-1);
      first_keys[first_n].block = b, first_keys[first_n].index = first_n, first_chain[first_n] = b;
      if ( !tsearch(&first_keys[first_n], &first_root, by_block) )
        FAIL(-1);
      ++first_n;
    }
  for ( b = flow_head_lv; b; b = (const unsigned int *)b[17] )
    if ( !filter_lv || filter_lv((int)b) )
    {
      if ( n == BLOCKS )
        FAIL(-1);
      if ( index_of(first_root, b) < 0 )
        FAIL(-1);
      keys[n].block = b, keys[n].index = n, chain[n] = b;
      if ( !tsearch(&keys[n], &root, by_block) )
        FAIL(-1);
      if ( !n )
        words = words_of((const unsigned int *)b[29]);
      ++n;
    }
  /* a block of the first chain only: cleared */
  for ( k = 0; k < first_n; ++k )
    if ( index_of(root, first_chain[k]) < 0 && !(is_zero((const unsigned int *)first_chain[k][29]) && is_zero((const unsigned int *)first_chain[k][30])) )
      FAIL(0);
  if ( !n )
    FAIL(1);
  if ( (unsigned long long)n * words > POOL || words > POOL / BLOCKS )
    FAIL(-1);
  for ( k = 0; k < n; ++k )
  {
    b = chain[k];
    if ( words_of((const unsigned int *)b[29]) != words || words_of((const unsigned int *)b[30]) != words || words_of((const unsigned int *)b[31]) != words
         || words_of((const unsigned int *)b[32]) != words )
      FAIL(0);
    memset(ins + (unsigned int)k * words, 0, 4 * words), memset(outs + (unsigned int)k * words, 0, 4 * words);
  }
  /* the predecessors (taken by the filter) of each: the blocks whose out reads its in */
  memset(first_predecessor, 0, sizeof(int) * (unsigned int)(n + 1));
  for ( k = 0; k < n; ++k )
  {
    int c = successors_of(chain[k], targets, EDGES), m, i;
    if ( c < 0 )
      FAIL(-1);
    for ( m = 0; m < c; ++m )
      if ( (i = index_of(root, targets[m])) >= 0 )
        ++first_predecessor[i + 1], ++edges;
  }
  if ( edges > EDGES )
    FAIL(-1);
  for ( k = 0; k < n; ++k )
    first_predecessor[k + 1] += first_predecessor[k];
  memcpy(queue, first_predecessor, sizeof(int) * (unsigned int)n);
  for ( k = 0; k < n; ++k )
  {
    int c = successors_of(chain[k], targets, EDGES), m, i;
    for ( m = 0; m < c; ++m )
      if ( (i = index_of(root, targets[m])) >= 0 )
        predecessors[queue[i]++] = k;
  }
  for ( k = 0; k < n; ++k )
    queued[k] = 1, queue[tail++ % BLOCKS] = k;
  while ( head != tail )
  {
    unsigned int *in, *out;
    int c, m;
    k = queue[head++ % BLOCKS], queued[k] = 0, in = ins + (unsigned int)k * words, out = outs + (unsigned int)k * words, b = chain[k];
    memset(out, 0, 4 * words);
    c = successors_of(b, targets, EDGES);
    for ( m = 0; m < c; ++m )
    {
      int i = index_of(root, targets[m]);
      const unsigned int *from = other;
      if ( i >= 0 )
        from = ins + (unsigned int)i * words;
      else if ( words_of((const unsigned int *)targets[m][29]) != words )
        FAIL(0);
      else
        flatten((const unsigned int *)targets[m][29], other);
      for ( w = 0; w < words; ++w )
        out[w] |= from[w];
    }
    flatten((const unsigned int *)b[32], minus), flatten((const unsigned int *)b[31], plus);
    for ( w = 0; w < words; ++w )
      scratch[w] = (out[w] & ~minus[w]) | plus[w];
    if ( memcmp(scratch, in, 4 * words) )
    {
      int s;
      memcpy(in, scratch, 4 * words);
      for ( s = first_predecessor[k]; s < first_predecessor[k + 1]; ++s )
        if ( !queued[predecessors[s]] )
          queued[predecessors[s]] = 1, queue[tail++ % BLOCKS] = predecessors[s];
    }
  }
  for ( k = 0; k < n && result; ++k )
    result = equal((const unsigned int *)chain[k][29], ins + (unsigned int)k * words) && equal((const unsigned int *)chain[k][30], outs + (unsigned int)k * words);
  FAIL(result);
#undef FAIL
}
