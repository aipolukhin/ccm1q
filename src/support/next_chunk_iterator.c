#include "compiler_abi.h"
#include "switch_strategy.h"

SdsSwitchCaseIterator *__cdecl next_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSwitchCaseIterator *iterator)
{
  SdsSwitchCaseChunk *chunk = iterator->chunk;
  unsigned int index_in_chunk = iterator->index_in_chunk + 1;

  if (index_in_chunk >= chunk->count) {
    chunk = chunk->next;
    index_in_chunk = 0;
  }
  *result = (SdsSwitchCaseIterator){iterator->case_index + 1, chunk,
                                  index_in_chunk, iterator->table};
  return result;
}
