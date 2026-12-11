/* 00481634 spill_list_unlink (READ: a spill record taken out of a doubly linked list) */
#include "ccm1q_raw.h"
SdsSpillBookkeepingCandidate *__cdecl spill_list_unlink(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_00481634");

SdsSpillBookkeepingCandidate *__cdecl spill_list_unlink(
        SdsSpillBookkeepingCandidate *record,
        SdsSpillBookkeepingCandidate **head)
{
  SdsSpillBookkeepingCandidate *result; // eax
  struct SdsSpillBookkeepingCandidate *next; // [esp+Ch] [ebp-Ch]
  struct SdsSpillBookkeepingCandidate *previous; // [esp+10h] [ebp-8h]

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
