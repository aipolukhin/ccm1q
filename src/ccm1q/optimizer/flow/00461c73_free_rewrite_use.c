/* 00461c73 free_rewrite_use (READ: a rewrite use's definitions freed, the use on the free list) */
#include "ccm1q_raw.h"
extern int *__cdecl free_objdef(int owner, int record_index) __asm__("FUN_00461d2e");
extern SdsSourceRewriteUseCandidate *rewrite_use_free_list __asm__("DAT_004b8794");
SdsSourceRewriteUseCandidate *__cdecl free_rewrite_use(SdsSourceRewriteUseCandidate *use) __asm__("FUN_00461c73");

SdsSourceRewriteUseCandidate *__cdecl free_rewrite_use(SdsSourceRewriteUseCandidate *use)
{
  int index; // [esp+Ch] [ebp-14h]
  int index_count; // [esp+10h] [ebp-10h]
  SdsSourceScopeOwnerCandidate *definition_owner; // [esp+14h] [ebp-Ch]
  SdsSourceOwnerIndexChunkCandidate *index_chunk; // [esp+18h] [ebp-8h]

  if ( !use->polymorphic_0c && use->owner_identity_10 && use->record_indices_1c )
  {
    definition_owner = (SdsSourceScopeOwnerCandidate *)use->owner_identity_10;
    for ( index_chunk = use->record_indices_1c; index_chunk; index_chunk = index_chunk->next )
    {
      index_count = index_chunk->count;
      for ( index = 0; index < index_count; ++index )
        free_objdef((int)definition_owner, ((_DWORD *)index_chunk)[index + 2]);
    }
  }
  use->next = rewrite_use_free_list;
  rewrite_use_free_list = use;
  return use;
}
