#include "compiler_abi.h"
#include "switch_strategy.h"

int __cdecl switch_case_target(const SdsSwitchCaseIterator *iterator)
{
  return iterator->chunk->entries[iterator->index_in_chunk].target;
}
