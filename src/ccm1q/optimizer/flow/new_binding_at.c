#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl new_owner_binding(SdsSourceScopeOwner *owner);
extern unsigned int secondary_occurrence_scale;
extern unsigned int primary_occurrence_scale;
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl ccm_header_grouping_key(SdsTypeHeader *type_header);
extern SdsSourceBinding *__cdecl binding_at_or_new(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
SdsSourceBinding *__cdecl new_binding_at(SdsSourceScopeOwner *owner, unsigned int position, int selector);

SdsSourceBinding *__cdecl new_binding_at(
        SdsSourceScopeOwner *owner,
        unsigned int position,
        int selector)
{
  int secondary_cost_scale;
  unsigned int pointer_grouping_key;
  SdsSourceBinding *parent_binding;
  SdsTypeHeader pointer_type;
  SdsTypeHeader *source_record;
  SdsSourceBinding *binding;
  SdsSourceBinding *binding_view;

  binding = new_owner_binding(owner);
  binding_view = binding;
  if ( selector )
  {
    binding_view->next_in_owner_list_candidate = owner->first_binding;
    owner->first_binding = binding;
  }
  else
  {
    binding_view->next_in_owner_list_candidate = owner->second_binding;
    owner->second_binding = binding;
    if ( owner->membership_index != -1 )
    {
      binding_view->cost_kind = 19;
      secondary_cost_scale = secondary_occurrence_scale;
      binding_view->occurrence_scale = primary_occurrence_scale;
      binding_view->weighted_occurrence_scale = secondary_cost_scale;
      source_record = (SdsTypeHeader *)owner->source_analysis_or_payload;
      make_pointer_type(source_record + 3, &pointer_type);
      pointer_grouping_key = ccm_header_grouping_key(&pointer_type);
      binding_view->grouping_key = pointer_grouping_key;
    }
  }
  if ( binding_view->cost_kind == 18 )
  {
    parent_binding = binding_at_or_new(owner->parent_cost_owner, position, 0);
    binding->cost_parent_chain = parent_binding;
  }
  else
  {
    binding->cost_parent_chain = 0;
  }
  return binding;
}
