/* 0048479a BINARY: track the source register's cached expressions in the destination register. */
#include "ccm1q_raw.h"

extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern SdsNodeCandidate *__cdecl trkreg(int tracked_register, SdsNodeCandidate *expression, int duplicate, char memory_class, SdsNodeCandidate *dependency_mask) __asm__("FUN_004845e0");
SdsReuseEntryCandidate *__cdecl copy_register_reuse_entries(int destination_register, int source_register) __asm__("FUN_0048479a");

SdsReuseEntryCandidate *__cdecl copy_register_reuse_entries(int destination_register, int source_register)
{
  for (SdsReuseEntryCandidate *entry = reuse_entries; entry; entry = entry->next)
    if (entry->register_id == source_register)
      trkreg(destination_register, entry->expression, 0, entry->memory_class, (SdsNodeCandidate *)entry->dependency_mask);
  return nullptr;
}
