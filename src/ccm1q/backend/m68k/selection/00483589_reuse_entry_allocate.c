/* 00483589 reuse_entry_allocate (READ: a reuse entry from the free list, or a new 20-byte block) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_free_entries __asm__("DAT_004bb8a4");
extern SdsReuseEntryCandidate **__cdecl allocate_block20(SdsReuseEntryCandidate **output) __asm__("FUN_00429bd9");
SdsReuseEntryCandidate *__cdecl reuse_entry_allocate(void) __asm__("FUN_00483589");

SdsReuseEntryCandidate *__cdecl reuse_entry_allocate(void)
{
  SdsReuseEntryCandidate *entry; // [esp+Ch] [ebp-4h] BYREF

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
