/* Inverse of spill_list_unlink (00481634), from its code: the record's neighbours are
   linked to each other (its previous's next, or the head, to its next; its next's
   previous to its previous); the record keeps its own links; the value is its next.  So
   the record goes back between them; 0 when the list is not one the unlink leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_spill_list_unlink(InvSpillRecord *record, InvSpillRecord **head)
{
  InvSpillRecord *next = record->next, *previous = record->previous;
  if ( (previous ? previous->next : *head) != next || (next && next->previous != previous) )
    return 0;
  if ( previous )
    previous->next = record;
  else
    *head = record;
  if ( next )
    next->previous = record;
  return 1;
}
