#include "compiler_abi.h"
#include "flow_blocks.h"

void free_pred_chunk(SdsSourceNeighborChunk *chunk)
{
  chunk->next = pred_chunk_free_list;
  pred_chunk_free_list = chunk;
}
