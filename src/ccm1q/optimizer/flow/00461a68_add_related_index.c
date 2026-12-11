/* 00461a68 add_related_index (READ: an index in the use's first chunk with room (6)) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl allocate_block32_54(_DWORD *a1) __asm__("FUN_00429f2f");
SdsSourceOwnerIndexChunkCandidate *__cdecl add_related_index(SdsSourceUseRecordCandidate *source_use, unsigned int related_index) __asm__("FUN_00461a68");

SdsSourceOwnerIndexChunkCandidate *__cdecl add_related_index(
        SdsSourceUseRecordCandidate *source_use,
        unsigned int related_index)
{
  SdsSourceOwnerIndexChunkCandidate *result; // eax
  struct SdsSourceOwnerIndexChunkCandidate *chunk; // [esp+Ch] [ebp-8h] BYREF
  SdsSourceOwnerIndexChunkCandidate *insertion_chunk; // [esp+10h] [ebp-4h]

  for ( chunk = source_use->record_indices_1c; chunk && chunk->count >= 6; chunk = chunk->next )
    ;
  if ( !chunk )
  {
    allocate_block32_54(&chunk);
    insertion_chunk = chunk;
    chunk->next = source_use->record_indices_1c;
    insertion_chunk->count = 0;
    source_use->record_indices_1c = chunk;
  }
  insertion_chunk = chunk;
  *(&chunk->first_owner_index_08 + chunk->count) = related_index;
  result = insertion_chunk;
  ++insertion_chunk->count;
  return result;
}
