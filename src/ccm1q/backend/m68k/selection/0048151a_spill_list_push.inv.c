/* Inverse of spill_list_push (0048151a), from its code: the record becomes the head, its
   next the old head, its previous 0, and the old head's previous the record.  So a list
   pushed onto has the record at its head with no previous: popping it gives the head
   back (the record's earlier links and the old head's earlier previous are overwritten:
   any).  0 when the list is not one the push leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_spill_list_push(const InvSpillRecord *record, InvSpillRecord **head)
{
  if ( *head != record || record->previous || (record->next && record->next->previous != record) )
    return 0;
  *head = record->next;
  return 1;
}
