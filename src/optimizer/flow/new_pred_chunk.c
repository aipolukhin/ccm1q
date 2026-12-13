#include "compiler_abi.h"

extern SdsSourceNeighborChunk *pred_chunk_free_list;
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
