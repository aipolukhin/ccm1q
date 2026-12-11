/* 004048f4 new_binding_at (READ: a new owner binding pushed on a list; on the second list with a membership kind 19, member scales and a pointer type's grouping key; a kind-18 one's parent chain) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl new_owner_binding(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_004049fa");
extern _DWORD ccm1q_ref_004a4c0c __asm__("DAT_004a4c0c");
extern _DWORD ccm1q_ref_004a4c08 __asm__("DAT_004a4c08");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern unsigned int __cdecl ccm_header_grouping_key(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004342a4");
extern SdsSourceBindingCandidate *__cdecl binding_at_or_new(SdsSourceScopeOwnerCandidate *owner, unsigned int raw_context, int list_selector) __asm__("FUN_004048a6");
SdsSourceBindingCandidate *__cdecl new_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int position, int selector) __asm__("FUN_004048f4");

SdsSourceBindingCandidate *__cdecl new_binding_at(
        SdsSourceScopeOwnerCandidate *owner,
        unsigned int position,
        int selector)
{
  int secondary_cost_scale; // eax
  unsigned int pointer_grouping_key; // eax
  SdsSourceBindingCandidate *parent_binding; // [esp+10h] [ebp-18h]
  SdsTypeHeaderCandidate pointer_type; // [esp+14h] [ebp-14h] BYREF
  SdsTypeHeaderCandidate *source_record; // [esp+1Ch] [ebp-Ch]
  SdsSourceBindingCandidate *binding; // [esp+20h] [ebp-8h]
  SdsSourceBindingCandidate *binding_view; // [esp+24h] [ebp-4h]

  binding = new_owner_binding(owner);
  binding_view = binding;
  if ( selector )
  {
    binding_view->next_in_owner_list_candidate = owner->first_binding_58;
    owner->first_binding_58 = binding;
  }
  else
  {
    binding_view->next_in_owner_list_candidate = owner->second_binding_5c;
    owner->second_binding_5c = binding;
    if ( owner->membership_index_20 != -1 )
    {
      binding_view->cost_kind_31 = 19;
      secondary_cost_scale = ccm1q_ref_004a4c0c;
      binding_view->cost_scale_40 = ccm1q_ref_004a4c08;
      binding_view->cost_scale_44 = secondary_cost_scale;
      source_record = (SdsTypeHeaderCandidate *)owner->source_analysis_or_payload_24;
      make_pointer_type(source_record + 3, &pointer_type);
      pointer_grouping_key = ccm_header_grouping_key(&pointer_type);
      binding_view->opaque_grouping_key_54 = pointer_grouping_key;
    }
  }
  if ( binding_view->cost_kind_31 == 18 )
  {
    parent_binding = binding_at_or_new(owner->parent_cost_owner_34, position, 0);
    binding->cost_parent_chain_34 = parent_binding;
  }
  else
  {
    binding->cost_parent_chain_34 = nullptr;
  }
  return binding;
}
