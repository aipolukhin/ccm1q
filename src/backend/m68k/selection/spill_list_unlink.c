#include "compiler_abi.h"
SdsSpillBookkeeping *__cdecl spill_list_unlink(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);

SdsSpillBookkeeping *__cdecl spill_list_unlink(
        SdsSpillBookkeeping *record,
        SdsSpillBookkeeping **head)
{
  SdsSpillBookkeeping *result;
  struct SdsSpillBookkeeping *next;
  struct SdsSpillBookkeeping *previous;

  next = record->next;
  previous = record->previous;
  if ( record->next )
    next->previous = previous;
  result = next;
  if ( previous )
    previous->next = next;
  else
    *head = next;
  return result;
}
