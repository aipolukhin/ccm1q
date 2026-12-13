#include "compiler_abi.h"

SdsSourceBinding **allocate_binding(SdsSourceBinding **output);
unsigned int lifetime_ordinal(SdsSourceBinding *binding);
SdsSourceBinding *new_group_binding(void)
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
