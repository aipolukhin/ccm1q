#include "compiler_abi.h"
extern int __cdecl bv_is_and_null(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern SdsSourceBinding *__cdecl new_binding_at(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
extern unsigned int statement_count;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
SdsSourceBinding *__cdecl merge_record_binding(SdsSourceScopeOwner *owner, unsigned int statement_index, const SdsBitmapChunk *incoming_owner_mask);

SdsSourceBinding *__cdecl merge_record_binding(
        SdsSourceScopeOwner *owner,
        unsigned int statement_index,
        const SdsBitmapChunk *incoming_owner_mask)
{
  struct SdsSourceBinding *later;
  struct SdsSourceBinding *binding_view;
  struct SdsSourceBinding *binding;

  for ( binding = owner->first_binding;
        binding
     && (binding->redirect_binding
      || (!binding->related_record_bitmap || bv_is_and_null(incoming_owner_mask, binding->related_record_bitmap))
      && !bv_test(&binding->statement_index_bitmap->next, statement_index));
        binding = binding->next_in_owner_list_candidate )
  {
    ;
  }
  if ( binding )
  {
    binding_view = binding;
    if ( !binding->related_record_bitmap )
    {
      binding_view = binding;
      binding->related_record_bitmap = bv_new(definition_set_bits, 0);
    }
    bv_or(binding_view->related_record_bitmap, incoming_owner_mask);
    for ( later = binding_view->next_in_owner_list_candidate; later; later = later->next_in_owner_list_candidate )
    {
      if ( !later->redirect_binding
        && later->related_record_bitmap
        && !bv_is_and_null(incoming_owner_mask, later->related_record_bitmap) )
      {
        bv_or(binding->statement_index_bitmap, later->statement_index_bitmap);
        bv_or(binding->related_record_bitmap, later->related_record_bitmap);
        binding->unsigned_cost_tie += later->unsigned_cost_tie;
        later->redirect_binding = binding;
        later->binding_flags |= 1u;
      }
    }
  }
  else
  {
    binding = new_binding_at(owner, statement_index, 1);
    binding->statement_index_bitmap = bv_new(statement_count, 0);
    binding->unsigned_cost_tie = 0;
    binding->related_record_bitmap = bv_new(definition_set_bits, 0);
    bv_cpy(binding->related_record_bitmap, incoming_owner_mask);
  }
  if ( !bv_test(&binding->statement_index_bitmap->next, statement_index) )
  {
    bv_set(binding->statement_index_bitmap, statement_index, 1);
    ++binding->unsigned_cost_tie;
  }
  return binding;
}
