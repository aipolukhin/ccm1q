#include "compiler_abi.h"
#include "switch_strategy.h"

extern int __cdecl ccm_template_error(char *message);
extern char str_chmake[];

SdsSwitchCaseIterator *__cdecl make_chunk_iterator(SdsSwitchCaseIterator *result,
    unsigned int table, unsigned int case_index)
{
  unsigned int index_in_chunk = case_index;
  SdsSwitchCaseChunk *chunk = *(SdsSwitchCaseChunk **)(table + 44);

  while (chunk && chunk->count <= index_in_chunk) {
    index_in_chunk -= chunk->count;
    chunk = chunk->next;
  }
  if (!chunk)
    ccm_template_error(str_chmake);
  *result = (SdsSwitchCaseIterator){case_index, chunk, index_in_chunk, table};
  return result;
}
