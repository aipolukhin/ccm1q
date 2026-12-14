#include "compiler_abi.h"

SdsSourceOwnerIndexChunk *allocate_related_index_chunk(void);
SdsSourceOwnerIndexChunk *add_related_index(SdsSourceUseRecord *source_use, unsigned int related_index);

SdsSourceOwnerIndexChunk *add_related_index(
        SdsSourceUseRecord *source_use,
        unsigned int related_index)
{
  struct SdsSourceOwnerIndexChunk *chunk;

  for ( chunk = source_use->record_indices; chunk && chunk->count >= SDS_DEFINITION_INDICES_PER_CHUNK; chunk = chunk->next )
    ;
  if ( !chunk )
  {
    chunk = allocate_related_index_chunk();
    chunk->next = source_use->record_indices;
    chunk->count = 0;
    source_use->record_indices = chunk;
  }
  chunk->indices[chunk->count++] = related_index;
  return chunk;
}
