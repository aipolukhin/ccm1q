#include "compiler_abi.h"
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern void *current_use_context;
extern void __cdecl set_expression_use(SdsExpression *expression_or_null, void *source_use);
extern unsigned int __cdecl related_record_index(SdsSourceScopeOwner *owner);
extern SdsSourceOwnerIndexChunk *__cdecl add_related_index(SdsSourceUseRecord *source_use, unsigned int related_index);
void __cdecl note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode);

void __cdecl note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode)
{
  unsigned int definition_index;
  SdsSourceRewriteUse *source_use;

  if ( owner_or_null )
  {
    source_use = find_rewrite_use(current_use_context, owner_or_null, 1);
    set_expression_use(expression, source_use);
    if ( !mode )
    {
      source_use->phase_data = (unsigned int)expression;
      ++source_use->definition_count;
      definition_index = related_record_index(owner_or_null);
      add_related_index(source_use, definition_index);
    }
  }
}
