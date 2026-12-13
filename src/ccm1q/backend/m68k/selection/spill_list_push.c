#include "compiler_abi.h"
SdsSpillBookkeeping *__cdecl spill_list_push(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);

SdsSpillBookkeeping *__cdecl spill_list_push(
        SdsSpillBookkeeping *record,
        SdsSpillBookkeeping **head)
{
  record->next = *head;
  record->previous = 0;
  if ( *head )
    (*head)->previous = record;
  *head = record;
  return record;
}
