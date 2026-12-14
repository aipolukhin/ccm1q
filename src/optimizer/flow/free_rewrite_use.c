#include "compiler_abi.h"
#include "object_uses.h"

void free_rewrite_use(SdsSourceRewriteUse *use)
{
  int index;
  int index_count;
  SdsSourceScopeOwner *definition_owner;
  SdsSourceOwnerIndexChunk *index_chunk;

  if ( !use->alias_class && use->owner_identity && use->record_indices )
  {
    definition_owner = use->owner_identity;
    for ( index_chunk = use->record_indices; index_chunk; index_chunk = index_chunk->next )
    {
      index_count = index_chunk->count;
      for ( index = 0; index < index_count; ++index )
        free_objdef(definition_owner, index_chunk->indices[index]);
    }
  }
  use->next = rewrite_use_free_list;
  rewrite_use_free_list = use;
}
