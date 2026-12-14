#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *index_pool;

SdsEventHandleChunk **allocate_index_chunk(SdsEventHandleChunk **allocation)
{
  SdsEventHandleChunk *chunk = (SdsEventHandleChunk *)bufd_ptrs(index_pool, sizeof(*chunk));
  *allocation = chunk;
  chunk->next = 0;
  chunk->count = 0;
  return allocation;
}
