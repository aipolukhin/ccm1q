/* 0040ac38 BINARY: test membership by address in a list linked at offset zero. */
#include "ccm1q_raw.h"

typedef struct LinkedRecord {
  const struct LinkedRecord *next;
} LinkedRecord;

BOOL __cdecl linked_list_contains_record(const LinkedRecord *record, const LinkedRecord *first) __asm__("FUN_0040ac38");

BOOL __cdecl linked_list_contains_record(const LinkedRecord *record, const LinkedRecord *first)
{
  for (const LinkedRecord *entry = first; entry; entry = entry->next)
    if (entry == record)
      return 1;
  return 0;
}
