/* Inverse of restore_reuse_list (00483673), from its code: each entry of the reuse list
   (DAT_004bb8a8) pushed on the free list (reuse_entry_free: its word 0 the free head),
   the list emptied; then from the snapshot: one reference, its list taken (the count 0);
   more, its list copied (copy_reuse_list: each copy from the free list's head or a new
   block, pushed) and the count one less; none, the template error.  (opt_64 prints the
   registers and the entries: not inverted.)  So with the lists after, the free list
   before the snapshot was taken or copied, Q, is the free list now (taken), or the copies
   that came off it (the first t in copying order: the reuse list now reversed; t the
   copies' number when the free list is left nonempty, else any up to it) and the free
   list now; the reuse list before is the first k of Q reversed (their next words lost):
   k any in [0, *k_high] (the entries reused lose their previous words), or *k_extra (-1:
   none) where Q's previous words chain from t to a 0.  The free list before is past the
   k.  Q's first max entries in positions[] (*count their number).  1 taken, 2 copied (the
   count before one more), 0 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *reuse_entries_restore __asm__("DAT_004bb8a8");
extern unsigned int *reuse_free_restore __asm__("DAT_004bb8a4");

int inv_restore_reuse_list(const unsigned int *snapshot, int *k_high, int *k_extra, const unsigned int **positions, int max, int *count)
{
  static const unsigned int *copies[4096], *sources[4096];
  const unsigned int *at, *previous = 0;
  int way, m = 0, n = 0, t = 0, i, j;
  *k_high = 0, *k_extra = -1, *count = 0;
  if ( !snapshot[1] && reuse_entries_restore == (const unsigned int *)snapshot[0] )
    way = 1;
  else if ( (int)snapshot[1] >= 1 )
  {
    /* the copies: the reuse list now (c_m .. c_1) of the snapshot's list (s_1 .. s_m) */
    way = 2;
    for ( at = (const unsigned int *)snapshot[0]; at; at = (const unsigned int *)at[0] )
      if ( m == 4096 )
        return 0;
      else
        sources[m++] = at;
    for ( at = reuse_entries_restore; at; previous = at, at = (const unsigned int *)at[0] )
      if ( n == m || at[1] != (unsigned int)previous || memcmp(at + 2, sources[m - 1 - n] + 2, 12) )
        return 0;
      else
        copies[m - 1 - n++] = at;
    if ( n != m )
      return 0;
    t = m;
  }
  else
    return 0;
  /* Q: the copies that came off the free list, then the free list now */
  for ( i = 0; i < t && *count < max; ++i )
    positions[(*count)++] = copies[i];
  for ( at = reuse_free_restore; at && *count < max; at = (const unsigned int *)at[0] )
    positions[(*count)++] = at;
  *k_high = t;
  /* past t: the previous words chain (Q[j]'s the next one's) to a 0 */
  for ( at = reuse_free_restore, j = t; at; at = (const unsigned int *)at[0], ++j )
  {
    if ( !at[1] )
    {
      *k_extra = j + 1;
      break;
    }
    if ( at[1] != at[0] )
      break;
  }
  if ( way == 2 && !reuse_free_restore )
    *k_extra = -1;   /* (the free list emptied: t any up to m, k up to it) */
  return way;
}
