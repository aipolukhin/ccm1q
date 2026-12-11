/* Inverse of add_natural_loop (0045376e), from its code: a new loop record (28 bytes:
   parent, sibling, first child, header +0xc, members +0x10, level +0x14, flags byte +0x18
   with 1 for a back edge from the header itself) for the back edge's block into the
   header; the header flagged 0x400 (+4), the back edge's block added (add_member_listed:
   an unflagged block flagged, a member, pushed on DAT_004b8678 by +0x84) with flag 1, then
   along that list each popped block's predecessors (+0x60 chunks) with flag 0; the
   header's loops (+0x88, by parent) of the same header (same_word_0c) not holding the
   new loop's blocks (all_members_listed) dissolved into it when one of their members is
   unflagged (has_unmarked_member; dissolve_loop), else one level deeper; then up to the
   first loop holding them all: the new loop its first child (one level deeper), or a new
   root (after the current loop DAT_004b867c, or the list DAT_004bd610) made current; the
   first other loop of the same header among its siblings from it (or the roots) moved
   under it; flag 2 for the header and each member that exits (is_mem_exit), every one's
   loop kept the deepest (keep_deepest_block: its flag cleared); the value 0.  So a
   candidate before (the blocks' flags, loop lists and +0x84 links, the loops' links and
   levels, the three globals) is a member when the code run on a model of it leaves the
   state now: the new loop's words and members, every block's and loop's words, the
   globals (inv_add_natural_loop_member: 1, or 0; -1 past the model's sizes or for a
   block or loop not in the candidate). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *loop_roots_natural __asm__("DAT_004bd610");
extern unsigned int *current_loop_natural __asm__("DAT_004b867c");
extern unsigned int *listed_blocks_natural __asm__("DAT_004b8678");

#define BLOCKS 4096
#define LOOPS 1024
#define MEMBERS 8192
typedef struct { const void *key; int index; } Key;
static Key block_keys[BLOCKS], loop_keys[LOOPS + 1];
static void *block_root, *loop_root;
static unsigned char flag[BLOCKS];
static const unsigned int *list[BLOCKS], *link[BLOCKS], *parent[LOOPS + 1], *sibling[LOOPS + 1], *child[LOOPS + 1];
static int level[LOOPS + 1], member_count, failed;
static const unsigned int *members[MEMBERS], *roots, *current, *worklist, *made_loop;
static unsigned char member_flags[MEMBERS];

static int by_key(const void *a, const void *b)
{
  const void *x = ((const Key *)a)->key, *y = ((const Key *)b)->key;
  return x < y ? -1 : x > y;
}

static void no_free(void *node)
{
  (void)node;
}

static int index_in(void *root, const void *key)
{
  Key probe, *const *found;
  probe.key = key, probe.index = -1;
  found = tfind(&probe, &root, by_key);
  if ( !found )
    return failed = 1, 0;
  return (*found)->index;
}
#define BI(b) index_in(block_root, (b))
#define LI(l) index_in(loop_root, (l))

/* list_contains: the loop on the block's list (+0x88, by parent) */
static int listed(const unsigned int *loop, const unsigned int *block)
{
  const unsigned int *at;
  int depth = 0;
  for ( at = list[BI(block)]; at && !failed && depth <= LOOPS + 1; at = parent[LI(at)], ++depth )
    if ( at == loop )
      return 1;
  return 0;
}

/* all_members_listed: the header and every member so far */
static int all_listed(const unsigned int *loop, const unsigned int *header)
{
  int m;
  if ( !listed(loop, header) )
    return 0;
  for ( m = 0; m < member_count; ++m )
    if ( !listed(loop, members[m]) )
      return 0;
  return 1;
}

static void append(const unsigned int *block, unsigned char f)
{
  if ( member_count == MEMBERS )
    failed = 1;
  else
    members[member_count] = block, member_flags[member_count++] = f;
}

/* add_member_listed */
static void add_listed(const unsigned int *block, unsigned char f)
{
  int i = BI(block);
  if ( flag[i] )
    return;
  flag[i] = 1, append(block, f), link[i] = worklist, worklist = block;
}

/* take_and_add_member: the block's list popped at the loop, an unflagged one added */
static void take(const unsigned int *block, unsigned char f, const unsigned int *loop)
{
  int i = BI(block);
  if ( list[i] == loop )
    list[i] = parent[LI(loop)];
  if ( !flag[i] )
    flag[i] = 1, append(block, f);
}

/* has_unmarked_member */
static int unmarked(const unsigned int *loop)
{
  const unsigned int *chunk;
  int j;
  for ( chunk = (const unsigned int *)loop[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( !flag[BI((const unsigned int *)chunk[2 + j])] )
        return 1;
  return 0;
}

/* decrement_tree_counts */
static void decrement(const unsigned int *node, int depth)
{
  for ( ; node && !failed; node = sibling[LI(node)] )
  {
    if ( depth > LOOPS )
    {
      failed = 1;
      return;
    }
    --level[LI(node)], decrement(child[LI(node)], depth + 1);
  }
}

/* dissolve_loop */
static void dissolve(const unsigned int *loop)
{
  const unsigned int *chunk, *last, *previous = 0, *at;
  int k = LI(loop), j, depth = 0;
  take((const unsigned int *)loop[3], ((const unsigned char *)loop)[24], loop);
  for ( chunk = (const unsigned int *)loop[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      take((const unsigned int *)chunk[2 + j], ((const unsigned char *)chunk)[104 + j], loop);
  decrement(child[k], 0);
  for ( last = child[k]; last && sibling[LI(last)] && !failed; last = sibling[LI(last)] )
    ;
  if ( last )
  {
    sibling[LI(last)] = sibling[k], parent[LI(last)] = parent[k], sibling[k] = child[k];
    if ( current == loop )
      current = last;
  }
  for ( at = level[k] == 1 ? roots : child[LI(parent[k])]; at != loop && !failed; at = sibling[LI(at)] )
    if ( !at || ++depth > LOOPS + 1 )
      failed = 1;
    else
      previous = at;
  if ( failed )
    return;
  if ( previous )
    sibling[LI(previous)] = sibling[k];
  else if ( level[k] == 1 )
    roots = sibling[k];
  else
    child[LI(parent[k])] = sibling[k];
  if ( current == loop )
    current = previous;
}

/* is_mem_exit on the model's flags (marker 0 or a fall without a next: the template error) */
static int out(const unsigned int *block)
{
  return !flag[BI(block)];
}

static int mem_exit(const unsigned int *block)
{
  const unsigned int *chunk;
  int i;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 0:
      return failed = 1, 0;
    case 1:
      if ( !block[0] )
        return failed = 1, 0;
      return out((const unsigned int *)block[0]);
    case 2: case 4: case 6: case 7:
      return out((const unsigned int *)block[10]);
    case 3:
      return out((const unsigned int *)block[10]) || (block[0] && out((const unsigned int *)block[0]));
    case 5:
      if ( out((const unsigned int *)block[10]) )
        return 1;
      for ( chunk = (const unsigned int *)((const unsigned int *)block[13])[1]; chunk; chunk = (const unsigned int *)chunk[0] )
        for ( i = 0; i < (int)chunk[1]; ++i )
          if ( out((const unsigned int *)chunk[2 * i + 3]) )
            return 1;
      return 0;
  }
  return 0;
}

/* keep_deepest_block */
static void keep(const unsigned int *block)
{
  int i = BI(block), l = LI(made_loop);
  flag[i] = 0;
  if ( !list[i] || level[LI(list[i])] < level[l] )
    list[i] = made_loop;
}

int inv_add_natural_loop_member(const unsigned int *header, const unsigned int *back, const unsigned int *made, unsigned int value, const InvNaturalLoop *before)
{
  const unsigned int *k, *v16, *v12 = 0, *chunk;
  unsigned char made_flags;
  int i, m, L, j, depth = 0, result = 1;
  if ( value || before->blocks > BLOCKS || before->loops > LOOPS || !made )
    return value ? 0 : -1;
  /* the model: the candidate's words, the new loop last */
  block_root = loop_root = 0, failed = 0, member_count = 0, made_loop = made;
  for ( i = 0; i < before->blocks; ++i )
  {
    block_keys[i].key = before->block[i], block_keys[i].index = i;
    if ( !tsearch(&block_keys[i], &block_root, by_key) )
      failed = 1;
    flag[i] = (before->flags[i] & 0x400) != 0, list[i] = (const unsigned int *)before->lists[i], link[i] = (const unsigned int *)before->links[i];
  }
  for ( i = 0; i < before->loops; ++i )
  {
    loop_keys[i].key = before->loop[i], loop_keys[i].index = i;
    if ( !tsearch(&loop_keys[i], &loop_root, by_key) )
      failed = 1;
    parent[i] = (const unsigned int *)before->words[4 * i], sibling[i] = (const unsigned int *)before->words[4 * i + 1], child[i] = (const unsigned int *)before->words[4 * i + 2];
    level[i] = (int)before->words[4 * i + 3];
  }
  L = before->loops, loop_keys[L].key = made, loop_keys[L].index = L;
  if ( !tsearch(&loop_keys[L], &loop_root, by_key) )
    failed = 1;
  parent[L] = sibling[L] = child[L] = 0, level[L] = 0;
  roots = before->roots, current = before->current, worklist = 0;
  /* the code on the model */
  made_flags = header == back;
  flag[BI(header)] = 1;
  add_listed(back, 1);
  while ( worklist && !failed )
  {
    const unsigned int *popped = worklist;
    worklist = link[BI(popped)];
    for ( chunk = (const unsigned int *)popped[24]; chunk; chunk = (const unsigned int *)chunk[0] )
      for ( j = 0; j < ((const unsigned short *)chunk)[2]; ++j )
        add_listed((const unsigned int *)chunk[2 + j], 0);
  }
  for ( k = list[BI(header)]; k && !failed && (const unsigned int *)k[3] == header && !all_listed(k, header); )
  {
    const unsigned int *next = parent[LI(k)];
    if ( unmarked(k) )
      dissolve(k);
    else
      ++level[LI(k)];
    k = next;
    if ( ++depth > LOOPS + 1 )
      failed = 1;
  }
  while ( k && !failed && !all_listed(k, header) )
    k = parent[LI(k)];
  if ( failed )
    goto done;
  child[L] = 0;
  if ( k )
    sibling[L] = child[LI(k)], child[LI(k)] = made, parent[L] = k, level[L] = level[LI(k)] + 1, v16 = made;
  else
  {
    if ( roots )
      sibling[LI(current)] = made;
    else
      roots = made;
    sibling[L] = 0, parent[L] = 0, level[L] = 1, current = made, v16 = roots;
  }
  for ( depth = 0; v16 && !failed && (v16 == made || (const unsigned int *)v16[3] != header); v16 = sibling[LI(v16)] )
    if ( ++depth > LOOPS + 1 )
      failed = 1;
    else
      v12 = v16;
  if ( v16 && !failed )
  {
    int vi = LI(v16);
    const unsigned int *v5 = sibling[vi];
    if ( v12 )
      sibling[LI(v12)] = v5;
    else if ( level[L] == 1 )
      roots = v5;
    else
      child[LI(parent[vi])] = v5;
    if ( current == v16 )
      current = v12;
    parent[vi] = made, sibling[vi] = 0, child[L] = v16;
  }
  if ( mem_exit(header) )
    made_flags |= 2;
  for ( m = 0; m < member_count; ++m )
    if ( mem_exit(members[m]) )
      member_flags[m] |= 2;
  keep(header);
  for ( m = 0; m < member_count; ++m )
    keep(members[m]);
  if ( failed )
    goto done;
  /* the state now against the model */
  if ( (const unsigned int *)made[0] != parent[L] || (const unsigned int *)made[1] != sibling[L] || (const unsigned int *)made[2] != child[L] || (const unsigned int *)made[3] != header
       || (int)made[5] != level[L] || ((const unsigned char *)made)[24] != made_flags )
    result = 0;
  for ( m = 0, chunk = (const unsigned int *)made[4]; chunk && result; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1] && result; ++j, ++m )
      if ( m >= member_count || (const unsigned int *)chunk[2 + j] != members[m] || ((const unsigned char *)chunk)[104 + j] != member_flags[m] )
        result = 0;
  if ( m != member_count )
    result = 0;
  for ( i = 0; i < before->blocks && result; ++i )
  {
    const unsigned int *b = before->block[i];
    if ( ((b[1] & 0x400) != 0) != flag[i] || (const unsigned int *)b[34] != list[i] || (const unsigned int *)b[33] != link[i] )
      result = 0;
  }
  for ( i = 0; i < before->loops && result; ++i )
  {
    const unsigned int *l = before->loop[i];
    if ( (const unsigned int *)l[0] != parent[i] || (const unsigned int *)l[1] != sibling[i] || (const unsigned int *)l[2] != child[i] || (int)l[5] != level[i] )
      result = 0;
  }
  if ( result && (loop_roots_natural != roots || current_loop_natural != current || listed_blocks_natural != worklist) )
    result = 0;
done:
  tdestroy(block_root, no_free), tdestroy(loop_root, no_free);
  return failed ? -1 : result;
}
