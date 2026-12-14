#include "compiler_abi.h"
#include "flow_blocks.h"

SdsSourceNeighborChunk **allocate_predecessor_chunk(SdsSourceNeighborChunk **output);

SdsSourceNeighborChunk *new_pred_chunk(void)
{
  SdsSourceNeighborChunk *chunk = pred_chunk_free_list;
  if (chunk)
    pred_chunk_free_list = chunk->next;
  else
    allocate_predecessor_chunk(&chunk);
  chunk->count = 0;
  chunk->next = 0;
  return chunk;
}
