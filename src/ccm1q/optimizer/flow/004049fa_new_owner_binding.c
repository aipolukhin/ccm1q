/* 004049fa new_owner_binding (READ: a binding of an owner with its scales, kind and key) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate **__cdecl allocate_binding(SdsSourceBindingCandidate **output) __asm__("FUN_00429ac0");
extern unsigned int __cdecl lifetime_ordinal(SdsSourceBindingCandidate *binding) __asm__("FUN_0044988f");
SdsSourceBindingCandidate *__cdecl new_owner_binding(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_004049fa");

SdsSourceBindingCandidate *__cdecl new_owner_binding(SdsSourceScopeOwnerCandidate *owner)
{
  unsigned int ordinal; // eax
  int secondary_cost_scale; // eax
  SdsSourceBindingCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsSourceBindingCandidate *binding; // [esp+10h] [ebp-4h]

  allocate_binding(&output);
  binding = output;
  output->scope_or_alias_owner_candidate = owner;
  ordinal = lifetime_ordinal(output);
  binding->ordinal_index_24 = ordinal;
  binding->cost_count_38 = 0;
  binding->cost_count_3c = 0;
  secondary_cost_scale = owner->cost_scale_second_3c;
  binding->cost_scale_40 = owner->cost_scale_first_38;
  binding->cost_scale_44 = secondary_cost_scale;
  binding->weighted_score_48 = 0;
  binding->surplus_4c = 0;
  binding->binding_flags = 0;
  binding->cost_kind_31 = owner->source_cost_kind_30;
  binding->unsigned_cost_tie_28 = 0;
  binding->opaque_grouping_key_54 = owner->opaque_grouping_key_48;
  binding->statement_index_bitmap_2c = nullptr;
  return output;
}
