#include "compiler_abi.h"
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern SdsSourceBinding *__cdecl new_binding_at(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
SdsSourceBinding *__cdecl statement_binding(SdsSourceScopeOwner *owner, unsigned int statement_index);

SdsSourceBinding *__cdecl statement_binding(SdsSourceScopeOwner *owner, unsigned int statement_index)
{
  struct SdsSourceBinding *binding;

  for ( binding = owner->first_binding;
        binding
     && (binding->redirect_binding
      || binding->related_record_bitmap && !bv_test(&binding->statement_index_bitmap->next, statement_index));
        binding = binding->next_in_owner_list_candidate )
  {
    ;
  }
  if ( !binding )
  {
    binding = new_binding_at(owner, statement_index, 1);
    binding->statement_index_bitmap = bv_new(statement_count, 0);
    binding->unsigned_cost_tie = 0;
    binding->related_record_bitmap = 0;
  }
  if ( !bv_test(&binding->statement_index_bitmap->next, statement_index) )
  {
    bv_set(binding->statement_index_bitmap, statement_index, 1);
    ++binding->unsigned_cost_tie;
  }
  return binding;
}
