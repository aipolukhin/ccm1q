#include "compiler_abi.h"
extern SdsSourceBinding **__cdecl allocate_binding(SdsSourceBinding **output);
extern unsigned int __cdecl lifetime_ordinal(SdsSourceBinding *binding);
SdsSourceBinding *__cdecl new_owner_binding(SdsSourceScopeOwner *owner);

SdsSourceBinding *__cdecl new_owner_binding(SdsSourceScopeOwner *owner)
{
  unsigned int ordinal;
  int secondary_cost_scale;
  SdsSourceBinding *output;
  SdsSourceBinding *binding;

  allocate_binding(&output);
  binding = output;
  output->scope_or_alias_owner_candidate = owner;
  ordinal = lifetime_ordinal(output);
  binding->ordinal_index = ordinal;
  binding->occurrence_count = 0;
  binding->weighted_occurrence_count = 0;
  secondary_cost_scale = owner->second_cost_scale;
  binding->occurrence_scale = owner->first_cost_scale;
  binding->weighted_occurrence_scale = secondary_cost_scale;
  binding->weighted_score = 0;
  binding->estimated_benefit = 0;
  binding->binding_flags = 0;
  binding->cost_kind = owner->source_cost_kind;
  binding->unsigned_cost_tie = 0;
  binding->grouping_key = owner->grouping_key;
  binding->statement_index_bitmap = 0;
  return output;
}
