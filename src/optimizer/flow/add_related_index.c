#include "compiler_abi.h"
extern unsigned int *__cdecl allocate_related_index_chunk(unsigned int *);
SdsSourceOwnerIndexChunk *__cdecl add_related_index(SdsSourceUseRecord *source_use, unsigned int related_index);

SdsSourceOwnerIndexChunk *__cdecl add_related_index(
        SdsSourceUseRecord *source_use,
        unsigned int related_index)
{
  SdsSourceOwnerIndexChunk *result;
  struct SdsSourceOwnerIndexChunk *chunk;
  SdsSourceOwnerIndexChunk *insertion_chunk;

  for ( chunk = source_use->record_indices; chunk && chunk->count >= 6; chunk = chunk->next )
    ;
  if ( !chunk )
  {
    allocate_related_index_chunk(&chunk);
    insertion_chunk = chunk;
    chunk->next = source_use->record_indices;
    insertion_chunk->count = 0;
    source_use->record_indices = chunk;
  }
  insertion_chunk = chunk;
  *(&chunk->first_owner_index + chunk->count) = related_index;
  result = insertion_chunk;
  ++insertion_chunk->count;
  return result;
}
