/* Inverse of order_dominator_tree (0043a43f), from its code: the root list (DAT_004bd6f0,
   by +0x54, the tail DAT_004b81c8) made anew: along the blocks (by word 0) each without
   predecessors (+0x60) or without flag 2 at +5 a root (appended: the head or the tail's
   +0x54, the tail it; +0x58 1, +0x54, +0x4c and +0x50 none), with flag 2 its branch built
   (build_dom_branch); then again along them each still unplaced (+0x58 0) a root, with flag
   2 built; the value the head.  A build attaches the blocks it reaches (attach_dom_block:
   placed, or a root appended at that time), so whether a block is unplaced at the second
   walk is its +0x58 before unless placed by the first walk or a call before.  So the
   blocks' +0x58 before, the tail before and the trace of the calls in order with their
   depth (the direct ones one deep) are a member when the code run on them gives the
   direct calls (each build of a root with the root's words at entry +0x4c, +0x50, +0x54
   none, +0x58 1 and the tail it), the roots in the order appended (the walks' and the
   attaches' with no ancestor) chained from the head by +0x54 to none, each with +0x58 1
   and +0x4c none (one not built +0x50 none), the head, the tail and the value now; each
   call's own effects are its inverse's (inv_order_dominator_tree_member: 1, or 0; -1
   unmodelled). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *dominator_head_order __asm__("DAT_004bd6f0");
extern unsigned int *dominator_tail_order __asm__("DAT_004b81c8");

static const InvDomCall *trace;
static int trace_count, cursor;
static void *placed;
static const unsigned int *head, *last;

static int by_block(const void *a, const void *b)
{
  return a < b ? -1 : a > b;
}

static void no_free(void *node)
{
  (void)node;
}

/* a root appended: chained after the last one (its +0x54 now), placed */
static int root(const unsigned int *block)
{
  if ( last ? last[21] != (unsigned int)block : head != 0 )
    return 0;
  if ( !head )
    head = block;
  last = block;
  return block[19] == 0 && block[22] == 1 && tsearch(block, &placed, by_block) ? 1 : -1;
}

/* a root's build: the direct call, then the calls under it: the blocks they place, the
   roots their attaches append */
static int build(const unsigned int *block)
{
  const InvDomCall *c;
  int r;
  if ( cursor >= trace_count || (c = &trace[cursor])->depth != 1 || c->kind != INV_DOM_BUILD || c->a != block
    || c->before[0] || c->before[1] || c->before[2] || c->before[3] != 1 || c->tail != (unsigned int)block )
    return 0;
  for ( ++cursor; cursor < trace_count && trace[cursor].depth > 1; ++cursor )
  {
    c = &trace[cursor];
    if ( c->kind != INV_DOM_PLACE || c->before[3] )
      continue;
    if ( cursor + 1 >= trace_count || trace[cursor + 1].kind != INV_DOM_BUILD || trace[cursor + 1].a != c->b )
      return 0;
    if ( trace[cursor + 1].before[0] )
    {
      if ( !tsearch(c->b, &placed, by_block) )
        return -1;
    }
    else if ( (r = root(c->b)) != 1 )
      return r;
  }
  return 1;
}

static int walk(const unsigned int *first, const unsigned int *depths_before, int block_count, int second)
{
  const unsigned int *block;
  int n, r;
  for ( block = first, n = 0; block; block = (const unsigned int *)block[0], ++n )
  {
    int flag2 = (((const unsigned char *)block)[5] & 2) != 0;
    if ( n == block_count )
      return -1;
    if ( second ? tfind(block, &placed, by_block) || depths_before[n] : block[24] && flag2 )
      continue;
    if ( (r = root(block)) != 1 || (r = flag2 ? build(block) : block[20] == 0) != 1 )
      return r;
  }
  return n == block_count;
}

int inv_order_dominator_tree_member(const unsigned int *first, const unsigned int *value, const unsigned int *depths_before, int block_count,
                                    const InvDomCall *calls, int count, const unsigned int *tail_before)
{
  int r;
  trace = calls, trace_count = count, cursor = 0, placed = 0, head = last = 0;
  if ( (r = walk(first, depths_before, block_count, 0)) == 1 )
    r = walk(first, depths_before, block_count, 1);
  tdestroy(placed, no_free), placed = 0;
  if ( r != 1 )
    return r;
  return cursor == trace_count && value == head && dominator_head_order == head && (last ? last[21] == 0 && dominator_tail_order == last : dominator_tail_order == tail_before);
}
