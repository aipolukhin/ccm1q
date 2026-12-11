/* Inverse of reuse_list_remove (0048389c), from its code: (with opt_64 a ";Removing:" note:
   not inverted) the entry's neighbours linked to each other, then reuse_entry_free (its
   first word, next, the free list).  So: off the free list (inv_reuse_entry_free), its next
   back from its previous's next (or the head) — the unlink left it there — and the entry
   linked back between them; 0 when the lists are not ones the call leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_reuse_list_remove(void **head, void **entry)
{
  void **previous = (void **)entry[1], **next;
  if ( !inv_reuse_entry_free(entry) )
    return 0;
  next = (void **)(previous ? previous[0] : *head);
  if ( next && next[1] != previous )
    return 0;
  entry[0] = next;
  if ( previous )
    previous[0] = entry;
  else
    *head = entry;
  if ( next )
    next[1] = entry;
  return 1;
}
