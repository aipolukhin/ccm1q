/* 00404253 new_group_binding (READ: allocates a zeroed group binding with a new ordinal) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate **__cdecl allocate_binding(SdsSourceBindingCandidate **output) __asm__("FUN_00429ac0");
extern unsigned int __cdecl lifetime_ordinal(SdsSourceBindingCandidate *binding) __asm__("FUN_0044988f");
SdsSourceBindingCandidate *__cdecl new_group_binding() __asm__("FUN_00404253");

SdsSourceBindingCandidate *__cdecl new_group_binding()
{
  unsigned int ordinal; // eax
  SdsSourceBindingCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsSourceBindingCandidate *group; // [esp+10h] [ebp-4h]

  allocate_binding(&output);
  group = output;
  output->scope_or_alias_owner_candidate = nullptr;
  ordinal = lifetime_ordinal(output);
  group->ordinal_index_24 = ordinal;
  group->cost_count_38 = 0;
  group->cost_count_3c = 0;
  group->weighted_score_48 = 0;
  group->surplus_4c = 0;
  group->binding_flags = 0;
  group->cost_kind_31 = 0;
  group->unsigned_cost_tie_28 = 0;
  return output;
}
