#include "compiler_abi.h"
extern int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern int __cdecl cost_threshold(int signed_kind, int signed_marker);
extern SdsSourceBinding *__cdecl cost_order_lower(SdsSourceBinding *binding);
void __cdecl consume_parent_cost(SdsSourceBinding *binding, int consumed_first, int consumed_second);

void __cdecl consume_parent_cost(SdsSourceBinding *binding, int consumed_first, int consumed_second)
{
  int weighted_score;
  struct SdsSourceBinding *cost_parent_chain;

  cost_parent_chain = binding->cost_parent_chain;
  if ( (cost_parent_chain->binding_flags & 1) == 0 )
  {
    cost_parent_chain->occurrence_count -= consumed_first;
    cost_parent_chain->weighted_occurrence_count -= consumed_second;
    cost_parent_chain->weighted_score = weighted_cost(
                                                (const SdsCostPair *)&cost_parent_chain->occurrence_scale,
                                                (const SdsCostPair *)&cost_parent_chain->occurrence_count);
    weighted_score = cost_parent_chain->weighted_score;
    cost_parent_chain->estimated_benefit = weighted_score - cost_threshold(cost_parent_chain->cost_kind, 1);
    cost_parent_chain->ranking_benefit = cost_parent_chain->estimated_benefit;
    cost_order_lower(cost_parent_chain);
    if ( cost_parent_chain->cost_kind == 18 )
      consume_parent_cost(cost_parent_chain, consumed_first, consumed_second);
  }
}
