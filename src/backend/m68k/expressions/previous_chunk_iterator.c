#include "compiler_abi.h"
#include "switch_strategy.h"

SdsSwitchCaseIterator *__cdecl previous_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSwitchCaseIterator *iterator)
{
  unsigned int case_index = iterator->case_index - 1;

  if (iterator->index_in_chunk == 0)
    return make_chunk_iterator(result, iterator->table, case_index);

  *result = *iterator;
  result->case_index = case_index;
  --result->index_in_chunk;
  return result;
}
