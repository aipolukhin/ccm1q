#include "compiler_abi.h"

typedef struct LinkedRecord {
  const struct LinkedRecord *next;
} LinkedRecord;

int __cdecl linked_list_contains_record(const LinkedRecord *record, const LinkedRecord *first);

int __cdecl linked_list_contains_record(const LinkedRecord *record, const LinkedRecord *first)
{
  for (const LinkedRecord *entry = first; entry; entry = entry->next)
    if (entry == record)
      return 1;
  return 0;
}
