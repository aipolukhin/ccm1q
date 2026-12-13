#include "compiler_abi.h"
extern SdsSourceBinding **__cdecl allocate_binding(SdsSourceBinding **output);
extern unsigned int __cdecl lifetime_ordinal(SdsSourceBinding *binding);
SdsSourceBinding *__cdecl new_group_binding();

SdsSourceBinding *__cdecl new_group_binding()
{
  unsigned int ordinal;
  SdsSourceBinding *output;
  SdsSourceBinding *group;

  allocate_binding(&output);
  group = output;
  output->scope_or_alias_owner_candidate = 0;
  ordinal = lifetime_ordinal(output);
  group->ordinal_index = ordinal;
  group->occurrence_count = 0;
  group->weighted_occurrence_count = 0;
  group->weighted_score = 0;
  group->estimated_benefit = 0;
  group->binding_flags = 0;
  group->cost_kind = 0;
  group->unsigned_cost_tie = 0;
  return output;
}
