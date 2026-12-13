#include "compiler_abi.h"
extern SdsReuseEntry *reuse_free_entries;
extern SdsReuseEntry **allocate_block20(SdsReuseEntry **output);
SdsReuseEntry *reuse_entry_allocate(void)
{
  SdsReuseEntry *entry;

  if ( reuse_free_entries )
  {
    entry = reuse_free_entries;
    reuse_free_entries = entry->next;
  }
  else
  {
    allocate_block20(&entry);
  }
  return entry;
}
