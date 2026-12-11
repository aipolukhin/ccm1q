/* 004837c5 reuse_entry_free (READ: a reuse entry pushed on the free entry list (DAT_004bb8a4)) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_free_entries __asm__("DAT_004bb8a4");
SdsReuseEntryCandidate *__cdecl reuse_entry_free(SdsReuseEntryCandidate *entry) __asm__("FUN_004837c5");

SdsReuseEntryCandidate *__cdecl reuse_entry_free(SdsReuseEntryCandidate *entry)
{
  entry->next = reuse_free_entries;
  reuse_free_entries = entry;
  return entry;
}
