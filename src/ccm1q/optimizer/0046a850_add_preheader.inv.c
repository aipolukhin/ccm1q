/* Inverse of add_preheader (0046a850), from its code: a new block (new_block; its first
   item its tail action's, +0x18 and +0x1c); none for a loop (+0xc header) heading the first
   block; else after the header's chain predecessor (word 0), or, when that one is in the
   loop (list_contains) and the header has flag 2 (+4), after the header's first outside
   predecessor ending in a jump (2, or 7 falling into the loop): that one now falls into it
   (end kind 1), the new block jumps (2) to the header (none such: 0); the new block the
   header's flags with 2; each outside predecessor of the header moved to it (sub_pred,
   add_predecessor, and when rpl_succ replaced a successor the counts: add_predecessors -1
   and 1), it the header's predecessor (add_predecessor); its ordinal (block_ordinal; past
   DAT_004bd63c the template error), +0x48 the header's, linked before the header on the
   +0x40/+0x44 chain, its dominators the header's without the header's bit, the header's
   dominator tree place (+0x4c parent, +0x50 first child, +0x54 sibling) its own with the
   header its only child (the parent's child, DAT_004bd6f0, or a sibling relinked), +0x58
   the header's less one, its tree bit and one more depth over its tree (mark_tree_bit: its
   dominators and the header's hold its bit); its record sets +0x64..+0x70 new,
   the in and out the union of its predecessors' outs (+0x68), its first item's +0x20 and
   +0x24 the same (+0x28, +0x2c new); its variable sets +0x74..+0x80 new, in and out the
   header's in (+0x74), its item's +0x30 and +0x34 the same (+0x38, +0x3c new); its loop
   list (+0x88) the loop's parent (+0x8c its level); each loop from the parent up gets it as
   a member (add_member) or, heading at the header, the header (with its flag) and the new
   block as its header (flags 0).  So a candidate before (the header's words and
   predecessor chunks, the chain predecessor, the outside predecessors' links and end
   kinds, the tree's words, the loops' headers and flags) and the trace of the calls made
   (sub_pred, add_predecessor, rpl_succ with its value, add_predecessors, block_ordinal with
   its value, mark_tree_bit, add_member) are a member when the code run on them gives the
   trace's calls in order and the state now (inv_add_preheader_member: 1, or 0; -1 past the
   model's sizes or for the template error's paths). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *dominator_root_preheader __asm__("DAT_004bd6f0");
extern unsigned int bit_masks_preheader[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int expected[WORDS], other[WORDS];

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
  if ( !vector )
    return 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    for ( w = 0; w < vector[1]; ++w )
      if ( vector[2 + w] )
        return 0;
  return 1;
}

/* list_contains: the loop on the block's list (+0x88, by parent) */
static int listed(const unsigned int *loop, const unsigned int *block)
{
  const unsigned int *at;
  int depth = 0;
  for ( at = (const unsigned int *)block[34]; at && depth < 4096; at = (const unsigned int *)at[0], ++depth )
    if ( at == loop )
      return 1;
  return 0;
}

/* the trace, read in order */
static const InvPreheaderCall *trace;
static int trace_count, trace_at;

static int expect(int kind, unsigned int a, unsigned int b, unsigned int c)
{
  const InvPreheaderCall *t;
  if ( trace_at >= trace_count )
    return 0;
  t = &trace[trace_at++];
  return t->kind == kind && t->a == a && t->b == b && t->c == c;
}

/* the next call's value (rpl_succ's, block_ordinal's) */
static unsigned int next_value(void)
{
  return trace_at < trace_count ? trace[trace_at].value : 0;
}

int inv_add_preheader_member(const unsigned int *first, const unsigned int *loop, const unsigned int *value, const InvPreheader *before, const InvPreheaderCall *calls, int count)
{
  static unsigned int chunk_counts[256], chunk_entries[256][8];
  const unsigned int *header = (const unsigned int *)loop[3], *p = value, *i = before->chain_predecessor, *jump_from = 0, *v18, *chunk;
  int c, j, k, words, r, n_chunks = before->chunk_count;
  unsigned int ordinal;
  trace = calls, trace_count = count, trace_at = 0;
  if ( header == first )
    return !value && !count;
  if ( !i )
    return -1;
  /* the place: after an outside jump into the header, or after the chain predecessor */
  if ( (header[1] & 2) && listed(loop, i) )
  {
    for ( k = 0; k < before->pred_count && !jump_from; ++k )
    {
      const unsigned int *pred = before->preds[k];
      if ( !listed(loop, pred) && (before->pred_markers[k] == 2 || (before->pred_markers[k] == 7 && listed(loop, before->pred_nexts[k]))) )
        jump_from = pred, j = k;
    }
    if ( !jump_from )
      return !value && !count;
    if ( !p || p[0] != before->pred_nexts[j] || (const unsigned int *)jump_from[0] != p || ((const unsigned char *)jump_from)[36] != 1 || ((const unsigned char *)p)[36] != 2
         || (const unsigned int *)p[10] != header )
      return 0;
  }
  else if ( !p || (const unsigned int *)i[0] != p || (const unsigned int *)p[0] != header )
    return 0;
  if ( (const unsigned int *)p[7] != (const unsigned int *)((const unsigned int *)p[5])[3] || p[6] != p[7] || p[1] != (header[1] | 2) )
    return 0;
  /* the predecessors moved: the header's chunks as before, walked as the code does */
  if ( n_chunks > 256 )
    return -1;
  for ( c = 0, k = 0; c < n_chunks; ++c )
  {
    if ( before->chunk_sizes[c] > 8 )
      return -1;
    chunk_counts[c] = (unsigned int)before->chunk_sizes[c];
    for ( j = 0; j < before->chunk_sizes[c]; ++j )
      chunk_entries[c][j] = (unsigned int)before->preds[k++];
  }
  for ( c = 0; c < n_chunks; ++c )
    for ( j = 0; j < (int)chunk_counts[c]; )
    {
      const unsigned int *pred = (const unsigned int *)chunk_entries[c][j];
      int cc, jj, found = 0;
      if ( listed(loop, pred) )
      {
        ++j;
        continue;
      }
      if ( !expect(INV_PREHEADER_SUB, (unsigned int)header, (unsigned int)pred, 0) )
        return 0;
      /* sub_pred: the first entry of it replaced by its chunk's last */
      for ( cc = 0; cc < n_chunks && !found; ++cc )
        for ( jj = 0; jj < (int)chunk_counts[cc] && !found; ++jj )
          if ( chunk_entries[cc][jj] == (unsigned int)pred )
            chunk_entries[cc][jj] = chunk_entries[cc][chunk_counts[cc] - 1], --chunk_counts[cc], found = 1;
      if ( !found )
        return -1;
      if ( !expect(INV_PREHEADER_ADD_PRED, (unsigned int)p, (unsigned int)pred, 0) )
        return 0;
      r = (int)next_value();
      if ( !expect(INV_PREHEADER_RPL, (unsigned int)pred, (unsigned int)header, (unsigned int)p) )
        return 0;
      if ( r && !(expect(INV_PREHEADER_ADDS, (unsigned int)header, 0xffffffffu, 0) && expect(INV_PREHEADER_ADDS, (unsigned int)p, 1, 0)) )
        return 0;
    }
  if ( !expect(INV_PREHEADER_ADD_PRED, (unsigned int)header, (unsigned int)p, 0) )
    return 0;
  ordinal = next_value();
  if ( !expect(INV_PREHEADER_ORDINAL, (unsigned int)p, 0, 0) || p[15] != ordinal )
    return 0;
  /* the chains, the dominators, the tree */
  if ( p[18] != header[18] || p[17] != before->reverse_next || (const unsigned int *)header[17] != p || (const unsigned int *)p[16] != header
       || (before->reverse_next && ((const unsigned int *)before->reverse_next)[16] != (unsigned int)p) )
    return 0;
  if ( (words = (int)words_of((const unsigned int *)header[23])) > WORDS || (int)words_of((const unsigned int *)p[23]) != words )
    return -1;
  flatten((const unsigned int *)header[23], expected);
  if ( (header[15] >> 5) < (unsigned int)words )
    expected[header[15] >> 5] &= ~bit_masks_preheader[header[15] & 31];
  if ( !equal((const unsigned int *)p[23], expected) )
    return 0;
  if ( p[19] != before->parent || (const unsigned int *)p[20] != header || p[21] != before->sibling || (const unsigned int *)header[19] != p || header[21] )
    return 0;
  if ( before->tree_previous ? ((const unsigned int *)before->tree_previous)[21] != (unsigned int)p
                             : before->parent ? ((const unsigned int *)before->parent)[20] != (unsigned int)p : dominator_root_preheader != p )
    return 0;
  /* (+0x58 the header's less one, then one more by mark_tree_bit over the new block's tree:
     the header's own one more) */
  if ( p[22] != before->depth || header[22] != before->depth + 1 || !expect(INV_PREHEADER_MARK, (unsigned int)p, p[15], 0) )
    return 0;
  /* the sets: the record in and out the union of the predecessors' outs, the variable in and out the header's in */
  if ( (words = (int)words_of((const unsigned int *)p[25])) > WORDS )
    return -1;
  memset(expected, 0, 4u * (unsigned int)words);
  for ( chunk = (const unsigned int *)p[24]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < ((const unsigned short *)chunk)[2]; ++j )
    {
      const unsigned int *out = (const unsigned int *)((const unsigned int *)chunk[2 + j])[26];
      unsigned int w;
      if ( (int)words_of(out) != words )
        return -1;
      flatten(out, other);
      for ( w = 0; w < (unsigned int)words; ++w )
        expected[w] |= other[w];
    }
  {
    const unsigned int *item = (const unsigned int *)p[6];
    if ( !equal((const unsigned int *)p[25], expected) || !equal((const unsigned int *)p[26], expected) || !is_zero((const unsigned int *)p[27]) || !is_zero((const unsigned int *)p[28])
         || !equal((const unsigned int *)item[8], expected) || !equal((const unsigned int *)item[9], expected) || !is_zero((const unsigned int *)item[10]) || !is_zero((const unsigned int *)item[11]) )
      return 0;
    if ( (words = (int)words_of((const unsigned int *)header[29])) > WORDS )
      return -1;
    flatten((const unsigned int *)header[29], expected);
    if ( !equal((const unsigned int *)p[29], expected) || !equal((const unsigned int *)p[30], expected) || !is_zero((const unsigned int *)p[31]) || !is_zero((const unsigned int *)p[32])
         || !equal((const unsigned int *)item[12], expected) || !equal((const unsigned int *)item[13], expected) || !is_zero((const unsigned int *)item[14]) || !is_zero((const unsigned int *)item[15]) )
      return 0;
  }
  /* the loops from the parent up */
  if ( p[34] != loop[0] || (loop[0] && p[35] != ((const unsigned int *)loop[0])[5]) )
    return 0;
  for ( k = 0, v18 = (const unsigned int *)loop[0]; v18; v18 = (const unsigned int *)v18[0], ++k )
  {
    if ( k >= before->loop_count )
      return -1;
    if ( before->loop_headers[k] == (unsigned int)header )
    {
      if ( !expect(INV_PREHEADER_ADD_MEMBER, (unsigned int)v18, (unsigned int)header, before->loop_flags[k]) || (const unsigned int *)v18[3] != p || ((const unsigned char *)v18)[24] )
        return 0;
    }
    else if ( !expect(INV_PREHEADER_ADD_MEMBER, (unsigned int)v18, (unsigned int)p, 0) )
      return 0;
  }
  return trace_at == trace_count;
}
