#include "compiler_abi.h"
#include "switch_strategy.h"

void copy_block_list(const SdsSwitchCaseChunk *source, SdsSwitchCaseChunk **head,
                     SdsSwitchCaseChunk **tail, int copy_entries)
{
  *head = 0;
  *tail = 0;
  for (const SdsSwitchCaseChunk *chunk = source; chunk; chunk = chunk->next) {
    SdsSwitchCaseChunk *copy;
    allocate_block128(&copy);
    if (copy_entries)
      ccm_copy_bytes_forward(copy, chunk, SDS_SWITCH_CASE_CHUNK_BYTES);
    else
      copy->count = 0;
    copy->next = 0;
    if (*tail)
      (*tail)->next = copy;
    else
      *head = copy;
    *tail = copy;
  }
}
