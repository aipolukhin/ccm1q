/* Inverse of reuse_entries_clear (004837e2), from its code: a nonzero argument sets the
   reuse list and the free list to 0 (anything before: lost); else every entry is removed
   (reuse_list_remove, in list order) and the scratch-register entries' masks invalidated
   in the list then empty (no effect).  So for 0: an empty list, and the free list's first
   k entries removed by it for every k up to the free list's length (the older ones were
   free before): that length (apply k: inv_reuse_list_remove k times); -1 for the reset
   (any lists before). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void **reuse_entries_clear_inverse __asm__("DAT_004bb8a8");
extern void **reuse_free_clear_inverse __asm__("DAT_004bb8a4");

int inv_reuse_entries_clear(int reset)
{
  void **e;
  int k = 0;
  if ( reset )
    return reuse_entries_clear_inverse || reuse_free_clear_inverse ? -2 : -1;
  if ( reuse_entries_clear_inverse )
    return -2;
  for ( e = reuse_free_clear_inverse; e; e = (void **)e[0] )
    ++k;
  return k;
}

void inv_reuse_entries_clear_apply(int k)
{
  while ( k-- > 0 )
    inv_reuse_list_remove((void **)&reuse_entries_clear_inverse, (void **)reuse_free_clear_inverse);
}
