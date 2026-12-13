#include "compiler_abi.h"
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern void *current_use_context;
extern void __cdecl set_expression_use(SdsExpression *expression_or_null, void *source_use);
extern unsigned int __cdecl related_record_index(SdsSourceScopeOwner *owner);
extern SdsSourceOwnerIndexChunk *__cdecl add_related_index(SdsSourceUseRecord *source_use, unsigned int related_index);
void __cdecl note_use_related_both(SdsExpression *expression_or_null, SdsSourceScopeOwner *owner_identity, int mode);

void __cdecl note_use_related_both(SdsExpression *expression_or_null, SdsSourceScopeOwner *owner_identity, int mode)
{
  unsigned int definition_index;
  SdsSourceRewriteUse *source_use;

  if ( owner_identity )
  {
    source_use = find_rewrite_use(current_use_context, owner_identity, 1);
    set_expression_use(expression_or_null, source_use);
    if ( !mode )
    {
      ++source_use->definition_count;
      ++source_use->definition_then_use_count;
      source_use->phase_data = (unsigned int)expression_or_null;
      definition_index = related_record_index(owner_identity);
      add_related_index(source_use, definition_index);
    }
  }
}
