/* Inverse of find_inv_lives (004508b0), from its code: for each scope owner (DAT_004bd650,
   by word 0) every block's flags 0xf000 (+4) cleared; a block with a statement using the
   owner (first_statement_with_use) flagged 0x1000 and pushed on a worklist
   (push_worklist_block: 0x2000, by +0x84), their common relation ancestor taken
   (common_relation_ancestor) and raised while its rank (+0x8c) is positive to its ancestor
   (+0x4c), flagged 0x8000; from the worklist each block not 0x8000 flags its predecessors
   (+0x60 chunks) 0x4000, pushing the unpushed; then each block by its flags 0xd000: the
   owner's acts added (add_acts) over its statements: 0x1000 to the last using it, 0x4000 and
   0x5000 all, 0x8000 all (the owner's +0x18 the first's index, +0x18), 0x9000 the first to
   the last using it, 0xc000 the last alone, 0xd000 the first using it to the end (each
   setting +0x18).  The predicates read the uses, which add_acts does not change (it sets a
   use's binding slot).  So the calls are read off the state after: the code run on a model
   of the flags for each owner (calls[]: add_acts' owner, first and last, in order; their
   number), the blocks' flags now the last owner's, each owner's +0x18 its last set; each
   add_acts' own effects its inverse's.  1, or 0 (-1 past the model). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *scope_owners_inv_lives __asm__("DAT_004bd650");
extern unsigned int *dominator_root_inv_lives __asm__("DAT_004bd6f0");

#define BLOCKS 4096
typedef struct { const unsigned int *block; int index; } Key;
static Key keys[BLOCKS];
static const unsigned int *blocks[BLOCKS], *next_work[BLOCKS];
static unsigned int flags[BLOCKS];
static int block_count;
static void *root;

static int by_block(const void *a, const void *b)
{
  const unsigned int *x = ((const Key *)a)->block, *y = ((const Key *)b)->block;
  return x < y ? -1 : x > y;
}

static void no_free(void *node)
{
  (void)node;
}

static int index_of(const unsigned int *block)
{
  Key probe, *const *found;
  probe.block = block;
  found = tfind(&probe, &root, by_block);
  return found ? (*found)->index : -1;
}

/* the first / last statement with a use of the identity (find_rewrite_use, not made) */
static const unsigned int *with_use(const unsigned int *statement, const void *owner, int backward)
{
  for ( ; statement; statement = (const unsigned int *)statement[backward ? 2 : 1] )
  {
    const unsigned int *use;
    for ( use = (const unsigned int *)statement[7]; use && (use[3] || (const void *)use[4] != owner); use = (const unsigned int *)use[0] )
      ;
    if ( use )
      return statement;
  }
  return 0;
}

/* common_relation_ancestor */
static const unsigned int *ancestor_of(const unsigned int *first, const unsigned int *second)
{
  const unsigned int *t;
  int depth = 0;
  if ( (int)second[22] < (int)first[22] )
    t = first, first = second, second = t;
  while ( first && inv_block_in_relation_holds(first, second, 1) != 1 && ++depth < 1 << 16 )
    first = (const unsigned int *)first[19];
  return first ? first : dominator_root_inv_lives;
}

static const InvDriverCall *trace;
static int trace_count, trace_at;

static int expect_acts(const unsigned int *owner, const unsigned int *first, const unsigned int *last)
{
  const InvDriverCall *c;
  if ( trace_at >= trace_count )
    return 0;
  c = &trace[trace_at++];
  return c->kind == INV_DRIVER_ACTS && c->a == (unsigned int)owner && c->b == (unsigned int)first && c->c == (unsigned int)last;
}

int inv_find_inv_lives_member(const unsigned int *first_block, const InvDriverCall *calls, int count)
{
  const unsigned int *owner, *block;
  int k, result = 1, any = 0;
  trace = calls, trace_count = count, trace_at = 0, root = 0, block_count = 0;
#define NEED(x) do { if ( !(x) ) { result = 0; goto done; } } while ( 0 )
  for ( block = first_block; block; block = (const unsigned int *)block[0] )
  {
    if ( block_count == BLOCKS )
      return -1;
    keys[block_count].block = block, keys[block_count].index = block_count, blocks[block_count] = block;
    if ( !tsearch(&keys[block_count], &root, by_block) )
      return -1;
    ++block_count;
  }
  for ( owner = scope_owners_inv_lives; owner; owner = (const unsigned int *)owner[0] )
  {
    const unsigned int *ancestor = 0, *head = 0, *location = 0;
    any = 1;
    for ( k = 0; k < block_count; ++k )
    {
      flags[k] = 0;
      if ( with_use((const unsigned int *)blocks[k][6], owner, 0) )
      {
        flags[k] |= 0x1000 | 0x2000, next_work[k] = head, head = blocks[k];
        ancestor = ancestor ? ancestor_of(ancestor, blocks[k]) : blocks[k];
      }
    }
    if ( !ancestor )
      continue;
    {
      const unsigned int *i;
      int a, depth = 0;
      for ( i = ancestor; (int)i[35] > 0 && ++depth < 1 << 16; i = ancestor )
      {
        const unsigned int *up = (const unsigned int *)i[19];
        if ( !up || ancestor == up )
          break;
        ancestor = up;
      }
      if ( (a = index_of(ancestor)) < 0 )
        NEED(0);
      flags[a] |= 0x8000;
    }
    while ( head )
    {
      int b = index_of(head);
      const unsigned int *chunk;
      if ( b < 0 )
        NEED(0);
      head = next_work[b];
      if ( flags[b] & 0x8000 )
        continue;
      for ( chunk = (const unsigned int *)blocks[b][24]; chunk; chunk = (const unsigned int *)chunk[0] )
      {
        int j;
        for ( j = 0; j < ((const unsigned short *)chunk)[2]; ++j )
        {
          int p = index_of((const unsigned int *)chunk[2 + j]);
          if ( p < 0 )
            NEED(0);
          flags[p] |= 0x4000;
          if ( !(flags[p] & 0x2000) )
            flags[p] |= 0x2000, next_work[p] = head, head = blocks[p];
        }
      }
    }
    for ( k = 0; k < block_count; ++k )
    {
      const unsigned int *b = blocks[k], *first, *last;
      switch ( flags[k] & 0xd000 )
      {
        case 0xc000:
          first = (const unsigned int *)b[7], location = first;
          NEED(expect_acts(owner, first, first));
          break;
        case 0xd000:
          NEED((first = with_use((const unsigned int *)b[6], owner, 0)));
          location = first;
          NEED(expect_acts(owner, first, (const unsigned int *)b[7]));
          break;
        case 0x9000:
          NEED((first = with_use((const unsigned int *)b[6], owner, 0)));
          location = first, last = with_use((const unsigned int *)b[7], owner, 1);
          NEED(expect_acts(owner, first, last));
          break;
        case 0x8000:
          first = (const unsigned int *)b[6], location = first;
          NEED(expect_acts(owner, first, (const unsigned int *)b[7]));
          break;
        case 0x5000: case 0x4000:
          NEED(expect_acts(owner, (const unsigned int *)b[6], (const unsigned int *)b[7]));
          break;
        case 0x1000:
          NEED(expect_acts(owner, (const unsigned int *)b[6], with_use((const unsigned int *)b[7], owner, 1)));
          break;
      }
    }
    if ( location )
      NEED(owner[6] == location[6]);
  }
  NEED(trace_at == trace_count);
  /* the blocks' flags now: the last owner's pass */
  if ( any )
    for ( k = 0; k < block_count; ++k )
      NEED((blocks[k][1] & 0xf000) == flags[k]);
done:
#undef NEED
  tdestroy(root, no_free);
  return result;
}
