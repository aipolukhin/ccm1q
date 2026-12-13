#include "compiler_abi.h"
#include "switch_strategy.h"

int __cdecl switch_case_value(const SdsSwitchCaseIterator *iterator)
{
  return iterator->chunk->entries[iterator->index_in_chunk].value;
}
