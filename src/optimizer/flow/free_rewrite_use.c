#include "compiler_abi.h"
extern int *__cdecl free_objdef(int owner, int record_index);
extern SdsSourceRewriteUse *rewrite_use_free_list;
SdsSourceRewriteUse *__cdecl free_rewrite_use(SdsSourceRewriteUse *use);

SdsSourceRewriteUse *__cdecl free_rewrite_use(SdsSourceRewriteUse *use)
{
  int index;
  int index_count;
  SdsSourceScopeOwner *definition_owner;
  SdsSourceOwnerIndexChunk *index_chunk;

  if ( !use->alias_class && use->owner_identity && use->record_indices )
  {
    definition_owner = (SdsSourceScopeOwner *)use->owner_identity;
    for ( index_chunk = use->record_indices; index_chunk; index_chunk = index_chunk->next )
    {
      index_count = index_chunk->count;
      for ( index = 0; index < index_count; ++index )
        free_objdef((int)definition_owner, ((unsigned int *)index_chunk)[index + 2]);
    }
  }
  use->next = rewrite_use_free_list;
  rewrite_use_free_list = use;
  return use;
}
