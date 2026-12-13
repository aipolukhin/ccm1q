/* Searches all entries in a compiler symbol list for the specified record. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
int __cdecl symbol_list_contains(const SdsSymbol *record, SdsNameListBlock *const *head);

int __cdecl symbol_list_contains(const SdsSymbol *record, SdsNameListBlock *const *head)
{
  for (const SdsNameListBlock *block = *head; block; block = block->next)
    for (int index = 0; index < block->count; ++index)
      if (block->records[index] == record)
        return 1;
  return 0;
}
