/* Inverse of dissolve_loop (00453e16), from its code: the loop's header (+0xc, its flag the
   byte +0x18) and its members (+0x10 chunks, by word 0: a count +4, blocks from +8, flag
   bytes from +0x68) taken into the record (take_and_add_member: a block's loop list
   (+0x88) popped when it starts with the loop, to the loop's parent (word 0); a block
   without flag 0x400 added as the record's member, flagged), its children (+8) one level
   less (decrement_tree_counts: +0x14 along +4 and +8), the last child (by +4) given the
   loop's sibling (+4) and parent, the loop's sibling its first child; then the loop
   unlinked from its parent's children (+8; level 1: the list DAT_004bd610): its
   predecessor's sibling (or the list's head) its sibling now; the current loop
   DAT_004b867c, when the loop, the last child (no children: the predecessor).  So the loop
   after gives (inv_dissolve_loop: *derived) the last child (the first along the first
   child's siblings whose parent is no longer the loop), the sibling before and the
   predecessor; a candidate before (those, the current loop, the walked blocks' lists and
   flags, the children's levels) is a member when the walk made again on it leaves the
   state now (inv_dissolve_loop_member: the blocks added the record's last members in
   order with their flags, the lists popped so, the levels one less, the links so): 1, or
   0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *loop_roots_dissolve __asm__("DAT_004bd610");
extern unsigned int *current_loop_dissolve __asm__("DAT_004b867c");

static void no_free(void *node)
{
  (void)node;
}

static int by_pointer(const void *a, const void *b)
{
  return a < b ? -1 : a > b;
}

/* the walked blocks: the header, then the members in order; their flags; their number */
static int walked(const unsigned int *loop, const unsigned int **blocks, unsigned char *flags, int max)
{
  const unsigned int *chunk;
  int n = 0, j;
  blocks[n] = (const unsigned int *)loop[3], flags[n++] = ((const unsigned char *)loop)[24];
  for ( chunk = (const unsigned int *)loop[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( n == max )
        return -1;
      else
        blocks[n] = (const unsigned int *)chunk[2 + j], flags[n++] = ((const unsigned char *)chunk)[104 + j];
  return n;
}

int inv_dissolve_loop(const unsigned int *loop, InvDissolveLoop *derived)
{
  const unsigned int *child = (const unsigned int *)loop[2], *head, *at;
  derived->last_child = 0, derived->next = (const unsigned int *)loop[1], derived->predecessor = 0;
  if ( child )
  {
    for ( at = child; at && (const unsigned int *)at[0] == loop; at = (const unsigned int *)at[1] )
      ;
    if ( !at || at[0] != loop[0] )
      return 0;
    derived->last_child = at, derived->next = (const unsigned int *)at[1];
    if ( (const unsigned int *)loop[1] != child )
      return 0;
  }
  head = loop[5] == 1 ? loop_roots_dissolve : (const unsigned int *)((const unsigned int *)loop[0])[2];
  if ( head == (const unsigned int *)loop[1] )
    return 1;
  for ( at = head; at && (const unsigned int *)at[1] != (const unsigned int *)loop[1]; at = (const unsigned int *)at[1] )
    ;
  derived->predecessor = at;
  return at != 0;
}

/* the levels along the children: the last child's siblings not followed */
static int levels_one_less(const unsigned int *node, const unsigned int *stop, const unsigned int *levels, int count, int *k, int depth)
{
  for ( ; node; node = node == stop ? 0 : (const unsigned int *)node[1] )
  {
    if ( *k >= count || depth > 4096 || node[5] + 1 != levels[*k] )
      return 0;
    ++*k;
    if ( !levels_one_less((const unsigned int *)node[2], 0, levels, count, k, depth + 1) )
      return 0;
  }
  return 1;
}

int inv_dissolve_loop_member(const unsigned int *record, const unsigned int *loop, const InvDissolveLoop *before)
{
  static const unsigned int *blocks[4096], *members[65536];
  static unsigned char flags[4096], member_flags[65536];
  const unsigned int *chunk, *c = (const unsigned int *)loop[2], *head;
  void *added = 0;
  int n = walked(loop, blocks, flags, 4096), k, m = 0, adds = 0, j, result = 1;
  if ( n < 0 || n != before->walked )
    return n < 0 ? -1 : 0;
  /* the record's members, flat */
  for ( chunk = (const unsigned int *)record[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( m == 65536 )
        return -1;
      else
        members[m] = (const unsigned int *)chunk[2 + j], member_flags[m++] = ((const unsigned char *)chunk)[104 + j];
  /* the walk again: a block's list popped once (then the parent), added once (then flagged) */
  for ( k = 0; k < n && result; ++k )
  {
    const unsigned int *block = blocks[k];
    int first = !tfind(block, &added, by_pointer), popped = first && before->lists[k] == loop;
    if ( !(block[1] & 0x400) )
      result = 0;
    else if ( first ? (popped ? (const unsigned int *)block[34] != (const unsigned int *)loop[0] : (const unsigned int *)block[34] != before->lists[k]) : 0 )
      result = 0;
    if ( first && before->unflagged[k] )
      ++adds;
    if ( first && !tsearch(block, &added, by_pointer) )
      result = -1;
  }
  /* the added ones: the record's last members, in order, with their flags */
  if ( result == 1 && adds > m )
    result = 0;
  tdestroy(added, no_free), added = 0;
  for ( k = 0, j = m - adds; k < n && result == 1; ++k )
  {
    const unsigned int *block = blocks[k];
    int first = !tfind(block, &added, by_pointer);
    if ( first && before->unflagged[k] )
    {
      if ( members[j] != block || member_flags[j] != flags[k] )
        result = 0;
      ++j;
    }
    if ( first && !tsearch(block, &added, by_pointer) )
      result = -1;
  }
  tdestroy(added, no_free);
  if ( result != 1 )
    return result;
  /* the children: one level less, the last given the loop's sibling and parent */
  if ( c )
  {
    k = 0;
    if ( !before->last_child || !levels_one_less(c, before->last_child, before->levels, before->level_count, &k, 0) || k != before->level_count )
      return 0;
    if ( (const unsigned int *)before->last_child[1] != before->next || before->last_child[0] != loop[0] || (const unsigned int *)loop[1] != c )
      return 0;
  }
  else if ( (const unsigned int *)loop[1] != before->next || before->level_count )
    return 0;
  /* unlinked: the predecessor's sibling (or the head) the loop's sibling now */
  head = loop[5] == 1 ? loop_roots_dissolve : (const unsigned int *)((const unsigned int *)loop[0])[2];
  if ( before->predecessor ? before->predecessor[1] != loop[1] : head != (const unsigned int *)loop[1] )
    return 0;
  /* the current loop */
  if ( before->current == loop )
    return current_loop_dissolve == (c ? before->last_child : before->predecessor);
  return current_loop_dissolve == before->current;
}
