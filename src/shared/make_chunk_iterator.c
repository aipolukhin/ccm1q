#include "compiler_abi.h"
#include "switch_strategy.h"

int ccm_template_error(char *message);
extern char str_chmake[];

SdsSwitchCaseIterator *make_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSourceBranchTable *table, unsigned int case_index)
{
  unsigned int index_in_chunk = case_index;
  SdsSwitchCaseChunk *chunk = table->sorted_targets;

  while (chunk && chunk->count <= index_in_chunk) {
    index_in_chunk -= chunk->count;
    chunk = chunk->next;
  }
  if (!chunk)
    ccm_template_error(str_chmake);
  *result = (SdsSwitchCaseIterator){case_index, chunk, index_in_chunk, table};
  return result;
}
