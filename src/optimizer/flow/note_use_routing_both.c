#include "compiler_abi.h"
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern void *current_use_context;
extern void __cdecl set_expression_use(SdsExpression *expression_or_null, void *source_use);
void __cdecl note_use_routing_both(SdsExpression *expression_or_null, void *owner_identity, int suppress_counting);

void __cdecl note_use_routing_both(SdsExpression *expression_or_null, void *owner_identity, int suppress_counting)
{
  SdsSourceRewriteUse *source_use;

  if ( owner_identity )
  {
    source_use = find_rewrite_use(current_use_context, owner_identity, 1);
    set_expression_use(expression_or_null, source_use);
    if ( !suppress_counting )
    {
      ++source_use->use_count;
      ++source_use->use_then_definition_count;
      source_use->phase_data = (unsigned int)expression_or_null;
    }
  }
}
