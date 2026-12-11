/* Inverse of reuse_list_push (004835cf), from its code: (with opt_64 a ";Adding:" note and
   the expression dump to asm_output: not inverted) the entry at the head, its previous 0,
   its next the old head, the old head's previous the entry.  So a list with the entry at
   its head and no previous is popped back (the entry's earlier links and the old head's
   previous any); 0 else. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_reuse_list_push(void **head, void **entry)
{
  void **next = (void **)entry[0];
  if ( *head != entry || entry[1] || (next && next[1] != entry) )
    return 0;
  *head = next;
  return 1;
}
