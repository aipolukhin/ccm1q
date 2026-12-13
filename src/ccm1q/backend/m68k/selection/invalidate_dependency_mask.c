#include "compiler_abi.h"
extern SdsReuseEntry *reuse_entries;
extern int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask);

void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask)
{
  SdsReuseEntry *next;
  SdsReuseEntry *entry;

  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( (entry->dependency_mask & invalidated_mask) != 0 )
      reuse_list_remove(&reuse_entries, entry);
  }
}
