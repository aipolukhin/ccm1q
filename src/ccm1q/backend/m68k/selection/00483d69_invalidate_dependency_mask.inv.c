/* Inverse of invalidate_dependency_mask (00483d69), from its code: every reuse entry whose dependency mask meets the mask is removed.
   The entries it removes go to the free list in list order (reuse_list_remove), each
   keeping its previous link; with opt_37 notes are printed (not inverted). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void **reuse_entries_00483d69 __asm__("DAT_004bb8a8");
extern void **reuse_free_00483d69 __asm__("DAT_004bb8a4");

static int removed(void **entry, unsigned int invalidated_mask)
{
  return (((unsigned int *)entry)[4] & invalidated_mask) != 0;
}

/* the removals undone (inv_reuse_list_remove, last removed first): the free list's first
   entries, each one the predicate removes; the survivors none it removes.  Every k from 0
   to that count is a preimage (the older free entries were free before): the count, or -1
   when a survivor is one it removes. */

int inv_invalidate_dependency_mask(unsigned int invalidated_mask)
{
  void **e;
  int k = 0;
  for ( e = reuse_entries_00483d69; e; e = (void **)e[0] )
    if ( removed(e, invalidated_mask) )
      return -1;
  for ( e = reuse_free_00483d69; e && removed(e, invalidated_mask); e = (void **)e[0] )
    ++k;
  return k;
}

/* the lists before for k removals */
void inv_invalidate_dependency_mask_apply(int k)
{
  while ( k-- > 0 )
    inv_reuse_list_remove((void **)&reuse_entries_00483d69, (void **)reuse_free_00483d69);
}
