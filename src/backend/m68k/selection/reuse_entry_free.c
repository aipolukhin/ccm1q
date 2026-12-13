#include "compiler_abi.h"
extern SdsReuseEntry *reuse_free_entries;
SdsReuseEntry *__cdecl reuse_entry_free(SdsReuseEntry *entry);

SdsReuseEntry *__cdecl reuse_entry_free(SdsReuseEntry *entry)
{
  entry->next = reuse_free_entries;
  reuse_free_entries = entry;
  return entry;
}
