/* 00483d69 invalidate_dependency_mask (READ: reuse entries whose dependency mask meets a mask removed) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");
void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask) __asm__("FUN_00483d69");

void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask)
{
  SdsReuseEntryCandidate *next; // [esp+Ch] [ebp-Ch]
  SdsReuseEntryCandidate *entry; // [esp+14h] [ebp-4h]

  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( (entry->dependency_mask & invalidated_mask) != 0 )
      reuse_list_remove(&reuse_entries, entry);
  }
}
