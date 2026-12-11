/* 00451317 merge_record_binding (READ: an owner's first-list binding meeting incoming records (or holding the statement), later meeting ones merged into it, else a new one; the statement set) */
#include "ccm1q_raw.h"
extern int __cdecl bv_is_and_null(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_004112bf");
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern SdsSourceBindingCandidate *__cdecl new_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int raw_context, int list_selector) __asm__("FUN_004048f4");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
SdsSourceBindingCandidate *__cdecl merge_record_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index, const SdsBitmapChunkCandidate *incoming_owner_mask) __asm__("FUN_00451317");

SdsSourceBindingCandidate *__cdecl merge_record_binding(
        SdsSourceScopeOwnerCandidate *owner,
        unsigned int statement_index,
        const SdsBitmapChunkCandidate *incoming_owner_mask)
{
  struct SdsSourceBindingCandidate *later; // [esp+14h] [ebp-10h]
  struct SdsSourceBindingCandidate *binding_view; // [esp+18h] [ebp-Ch]
  struct SdsSourceBindingCandidate *binding; // [esp+20h] [ebp-4h]

  for ( binding = owner->first_binding_58;
        binding
     && (binding->redirect_binding_20
      || (!binding->related_record_bitmap_1c || bv_is_and_null(incoming_owner_mask, binding->related_record_bitmap_1c))
      && !bv_test(&binding->statement_index_bitmap_2c->next, statement_index));
        binding = binding->next_in_owner_list_candidate )
  {
    ;
  }
  if ( binding )
  {
    binding_view = binding;
    if ( !binding->related_record_bitmap_1c )
    {
      binding_view = binding;
      binding->related_record_bitmap_1c = bv_new(definition_set_bits, 0);
    }
    bv_or(binding_view->related_record_bitmap_1c, incoming_owner_mask);
    for ( later = binding_view->next_in_owner_list_candidate; later; later = later->next_in_owner_list_candidate )
    {
      if ( !later->redirect_binding_20
        && later->related_record_bitmap_1c
        && !bv_is_and_null(incoming_owner_mask, later->related_record_bitmap_1c) )
      {
        bv_or(binding->statement_index_bitmap_2c, later->statement_index_bitmap_2c);
        bv_or(binding->related_record_bitmap_1c, later->related_record_bitmap_1c);
        binding->unsigned_cost_tie_28 += later->unsigned_cost_tie_28;
        later->redirect_binding_20 = binding;
        later->binding_flags |= 1u;
      }
    }
  }
  else
  {
    binding = new_binding_at(owner, statement_index, 1);
    binding->statement_index_bitmap_2c = bv_new(statement_count, 0);
    binding->unsigned_cost_tie_28 = 0;
    binding->related_record_bitmap_1c = bv_new(definition_set_bits, 0);
    bv_cpy(binding->related_record_bitmap_1c, incoming_owner_mask);
  }
  if ( !bv_test(&binding->statement_index_bitmap_2c->next, statement_index) )
  {
    bv_set(binding->statement_index_bitmap_2c, statement_index, 1);
    ++binding->unsigned_cost_tie_28;
  }
  return binding;
}
