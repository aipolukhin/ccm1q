/* Inverse of copy_reuse_list (00483512), from its code: (with opt_64 ";copytlist") each
   entry of the given list copied (reuse_entry_allocate, its words) and pushed onto the
   head (reuse_list_push), in order.  So the head after holds the copies of the list in
   reverse order first; the head before is past them (inv_reuse_list_push each, the
   allocation inv_reuse_entry_allocate; each copy below the head had previous 0, its own
   push's): their number, -1 when the head does not start so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_copy_reuse_list(void **head, const unsigned int *list)
{
  static const unsigned int *sources[4096];
  const unsigned int *source;
  unsigned int *at;
  int n = 0, k;
  for ( source = list; source; source = (const unsigned int *)*source )
    if ( n == 4096 )
      return -1;
    else
      sources[n++] = source;
  /* the copies: the k-th from the head is the (n-1-k)-th of the list, its words (but the links) */
  for ( k = 0, at = (unsigned int *)*head; k < n; ++k, at = (unsigned int *)*at )
    if ( !at || memcmp(at + 2, sources[n - 1 - k] + 2, 12) )
      return -1;
  for ( k = 0; k < n; ++k )
  {
    void **entry = (void **)*head;
    if ( !inv_reuse_list_push(head, entry) )
      return -1;
    /* the copy below was the head its own push left: its previous 0 then (the list's head
       before the call keeps the push's "any") */
    if ( k < n - 1 && *head )
      ((void **)*head)[1] = 0;
  }
  return n;
}
