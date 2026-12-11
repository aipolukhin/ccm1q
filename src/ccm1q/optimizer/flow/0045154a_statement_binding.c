/* 0045154a statement_binding (READ: an owner's first-list binding holding a statement (or with no related bitmap), else a new one; the statement set) */
#include "ccm1q_raw.h"
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern SdsSourceBindingCandidate *__cdecl new_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int raw_context, int list_selector) __asm__("FUN_004048f4");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
SdsSourceBindingCandidate *__cdecl statement_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index) __asm__("FUN_0045154a");

SdsSourceBindingCandidate *__cdecl statement_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index)
{
  struct SdsSourceBindingCandidate *binding; // [esp+Ch] [ebp-8h]

  for ( binding = owner->first_binding_58;
        binding
     && (binding->redirect_binding_20
      || binding->related_record_bitmap_1c && !bv_test(&binding->statement_index_bitmap_2c->next, statement_index));
        binding = binding->next_in_owner_list_candidate )
  {
    ;
  }
  if ( !binding )
  {
    binding = new_binding_at(owner, statement_index, 1);
    binding->statement_index_bitmap_2c = bv_new(statement_count, 0);
    binding->unsigned_cost_tie_28 = 0;
    binding->related_record_bitmap_1c = nullptr;
  }
  if ( !bv_test(&binding->statement_index_bitmap_2c->next, statement_index) )
  {
    bv_set(binding->statement_index_bitmap_2c, statement_index, 1);
    ++binding->unsigned_cost_tie_28;
  }
  return binding;
}
