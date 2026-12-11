/* 0048151a spill_list_push (READ: a spill record pushed at the head of a doubly linked list) */
#include "ccm1q_raw.h"
SdsSpillBookkeepingCandidate *__cdecl spill_list_push(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_0048151a");

SdsSpillBookkeepingCandidate *__cdecl spill_list_push(
        SdsSpillBookkeepingCandidate *record,
        SdsSpillBookkeepingCandidate **head)
{
  record->next = *head;
  record->previous = nullptr;
  if ( *head )
    (*head)->previous = record;
  *head = record;
  return record;
}
