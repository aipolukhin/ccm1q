#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl new_binding_at(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern int __cdecl ccm_template_error(char *Source);
extern char str_add_acts[];
void __cdecl add_acts(SdsSourceScopeOwner *owner, SdsSourceStatement *first, SdsSourceStatement *inclusive_last);

void __cdecl add_acts(
        SdsSourceScopeOwner *owner,
        SdsSourceStatement *first,
        SdsSourceStatement *inclusive_last)
{
  SdsSourceRewriteUse *statement_use;
  SdsBitmapChunk *statement_bits;
  SdsSourceStatement *acts_statement;
  struct SdsSourceBinding *binding;

  if ( first )
  {
    binding = owner->second_binding;
    if ( !binding )
      binding = new_binding_at(owner, first->statement_index, 0);
    statement_bits = binding->statement_index_bitmap;
    if ( !statement_bits )
    {
      statement_bits = bv_new(statement_count, 0);
      binding->statement_index_bitmap = statement_bits;
    }
    if ( inclusive_last )
      inclusive_last = inclusive_last->next;
    for ( acts_statement = first;
          acts_statement && acts_statement != inclusive_last;
          acts_statement = acts_statement->next )
    {
      bv_set(statement_bits, acts_statement->statement_index, 1);
      ++binding->unsigned_cost_tie;
      statement_use = find_rewrite_use(acts_statement, owner, 0);
      if ( statement_use )
      {
        if ( statement_use->invariant_binding )
          ccm_template_error(str_add_acts);
        statement_use->invariant_binding = binding;
      }
    }
  }
}
