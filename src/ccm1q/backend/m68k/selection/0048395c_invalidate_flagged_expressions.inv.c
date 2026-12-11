/* Inverse of invalidate_flagged_expressions (0048395c), from its code: every reuse entry whose expression has a node with one of the flags (count_flagged_nodes) is removed.
   The entries it removes go to the free list in list order (reuse_list_remove), each
   keeping its previous link; with opt_37 notes are printed (not inverted). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void **reuse_entries_0048395c __asm__("DAT_004bb8a8");
extern void **reuse_free_0048395c __asm__("DAT_004bb8a4");
extern int __cdecl count_flagged_invalidate(void *node, short flags) __asm__("FUN_00420c5a");
static int removed(void **entry, short node_flags)
{
  return count_flagged_invalidate(((void **)entry)[3], node_flags) != 0;
}

/* the removals undone (inv_reuse_list_remove, last removed first): the free list's first
   entries, each one the predicate removes; the survivors none it removes.  Every k from 0
   to that count is a preimage (the older free entries were free before): the count, or -1
   when a survivor is one it removes. */

int inv_invalidate_flagged_expressions(short node_flags)
{
  void **e;
  int k = 0;
  for ( e = reuse_entries_0048395c; e; e = (void **)e[0] )
    if ( removed(e, node_flags) )
      return -1;
  for ( e = reuse_free_0048395c; e && removed(e, node_flags); e = (void **)e[0] )
    ++k;
  return k;
}

/* the lists before for k removals */
void inv_invalidate_flagged_expressions_apply(int k)
{
  while ( k-- > 0 )
    inv_reuse_list_remove((void **)&reuse_entries_0048395c, (void **)reuse_free_0048395c);
}
