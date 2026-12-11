/* Inverse of reuse_entry_free (004837c5), from its code: the entry's first word takes the
   free list (reuse_free_entries), the entry becomes the list.  So the list's first entry
   gives the list back (its first word overwritten: any); 0 when the entry is not first. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *reuse_free_entries_inverse __asm__("DAT_004bb8a4");

int inv_reuse_entry_free(void *entry)
{
  if ( reuse_free_entries_inverse != entry )
    return 0;
  reuse_free_entries_inverse = *(void **)entry;
  return 1;
}
