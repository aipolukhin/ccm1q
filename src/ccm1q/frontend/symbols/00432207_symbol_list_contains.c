/* 00432207 symbol_list_contains (READ: IDA. Searches all entries in a compiler symbol list for the specified record.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
int __cdecl symbol_list_contains(const SdsNominalRecordCandidate *record, SdsNameListBlock *const *head) __asm__("FUN_00432207");

int __cdecl symbol_list_contains(const SdsNominalRecordCandidate *record, SdsNameListBlock *const *head)
{
  for (const SdsNameListBlock *block = *head; block; block = block->next)
    for (int index = 0; index < block->count; ++index)
      if (block->records[index] == record)
        return 1;
  return 0;
}
